#include "game_snapshot.h"
#ifdef CODEX_RECORDING
#include "recording/controller.h"
#endif
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <mutex>
#include <utility>
#include <thread>
#include <iostream>

namespace codex::monitor {
void render(Gdiplus::Graphics&, int, int, const Snapshot&);

namespace {
constexpr UINT updateFrame = WM_APP + 1;
constexpr UINT consoleEnded = WM_APP + 2;

struct Window {
    std::mutex guard;
    std::optional<Snapshot> pending;
    Snapshot visible;
    bool closed = false;
    bool done = false;
};

LRESULT CALLBACK procedure(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    if (msg == WM_NCCREATE) {
        auto* info = reinterpret_cast<CREATESTRUCTW*>(l);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(info->lpCreateParams));
    }
    auto* window = reinterpret_cast<Window*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (!window) return DefWindowProcW(hwnd, msg, w, l);
    switch (msg) {
    case updateFrame:
        if (window->closed) return 0;
        {
            std::lock_guard<std::mutex> lock(window->guard);
            if (!window->pending) return 0;
            window->visible = std::move(*window->pending);
            window->pending.reset();
        }
        InvalidateRect(hwnd, nullptr, FALSE);
        UpdateWindow(hwnd);
        return 1;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        HDC dc = BeginPaint(hwnd, &paint);
        RECT r{};
        GetClientRect(hwnd, &r);
        if (r.right > 0 && r.bottom > 0 && !window->closed) {
            Gdiplus::Bitmap buffer(r.right, r.bottom);
            {
                Gdiplus::Graphics canvas(&buffer);
                render(canvas, r.right, r.bottom, window->visible);
            }
            Gdiplus::Graphics screen(dc);
            screen.DrawImage(&buffer, 0, 0, r.right, r.bottom);
        }
        EndPaint(hwnd, &paint);
        return 0;
    }
    case WM_CLOSE:
#ifdef CODEX_RECORDING
        recording::stop();
#endif
        // Keep the message target alive while the console is blocked on stdin.
        ShowWindow(hwnd, SW_HIDE);
        window->closed = true;
        window->visible = Snapshot{};
        if (window->done) PostQuitMessage(0);
        return 0;
    case consoleEnded:
        window->done = true;
#ifdef CODEX_RECORDING
        PostQuitMessage(0);
#endif
        if (window->closed || window->visible.stage != Stage::Results) PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(hwnd, msg, w, l);
    }
}
} // namespace

int runWindow(int (*play)()) {
    SetProcessDPIAware();
    Gdiplus::GdiplusStartupInput startup;
    ULONG_PTR token = 0;
    if (Gdiplus::GdiplusStartup(&token, &startup, nullptr) != Gdiplus::Ok) {
        std::cerr << "Graphics unavailable. Continuing in console.\n";
        return play();
    }

    WNDCLASSW wc{};
    wc.lpfnWndProc = procedure;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"CodexFieldJournal";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    Window window;
    RECT area{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &area, 0);
    const int width = (area.right - area.left) / 2;
    const int height = area.bottom - area.top;
    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"Codex Naturalis   /   Field Journal",
        WS_OVERLAPPEDWINDOW, area.right - width, area.top, width, height,
        nullptr, nullptr, wc.hInstance, &window);
    if (!hwnd) {
        Gdiplus::GdiplusShutdown(token);
        std::cerr << "Window unavailable. Continuing in console.\n";
        return play();
    }
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    int result = 0;
    std::thread console([&] {
        Observer bridge;
        bridge.publish = [hwnd, &window](const Snapshot& snapshot) {
            {
                std::lock_guard<std::mutex> lock(window.guard);
                window.pending = snapshot;
            }
            // The handoff prompt must not appear until the previous hand is hidden.
            // Never hold the mailbox lock while waiting for the display thread.
            if (!SendMessageW(hwnd, updateFrame, 0, 0)) {
                std::lock_guard<std::mutex> lock(window.guard);
                window.pending.reset();
                observer = nullptr;
            }
        };
        observer = &bridge;
        try {
            result = play();
        } catch (const std::exception& e) {
            std::cerr << e.what() << '\n';
            result = 1;
        }
        observer = nullptr;
        PostMessageW(hwnd, consoleEnded, 0, 0);
    });

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    console.join();
    DestroyWindow(hwnd);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    Gdiplus::GdiplusShutdown(token);
    return result;
}
} // namespace codex::monitor
