#include "controller.h"
#include "history.h"
#include "gui/game_snapshot.h"
#include <atomic>
#include <utility>
#include <iostream>
#include <sstream>

namespace recording {
namespace {
using namespace codex::monitor;
std::atomic<bool> closing{false};
enum Command { Undo = 1, Redo, Save, Load, NewGame };
struct Restart {};
struct Exit {};

std::wstring wide(const std::string& s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0);
    std::wstring result(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), result.data(), n);
    return result;
}

std::string utf8(const std::wstring& s) {
    int n = WideCharToMultiByte(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0, nullptr, nullptr);
    std::string result(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, s.data(), int(s.size()), result.data(), n, nullptr, nullptr);
    return result;
}

// The existing console worker owns the panel, timeline and input buffer.
// Its message pump runs at every input boundary, including after scoring.
class Controller : public std::streambuf {
    History history;
    HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    HWND panel{}, status{};
    unsigned extraEnters = 0;
    unsigned command = 0;
    std::wstring notice = L"Ready";
    std::wstring slot = GetFileAttributesA(History::file) == INVALID_FILE_ATTRIBUTES
        ? L"No save" : L"Save found";
    std::string line;
    size_t consumed = 0;
    bool restoring = false;
    std::ostringstream output;
    Observer proxy;
    Observer* display = observer;

    static LRESULT CALLBACK procedure(HWND h, UINT msg, WPARAM w, LPARAM l) {
        if (msg == WM_NCCREATE)
            SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(
                reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams));
        auto self = reinterpret_cast<Controller*>(GetWindowLongPtrW(h, GWLP_USERDATA));
        if (msg == WM_CLOSE) {
            stop();
            return 0;
        }
        if (self && msg == WM_COMMAND && HIWORD(w) == BN_CLICKED) {
            PostMessageW(h, WM_APP, LOWORD(w), 0);
            return 0;
        }
        if (self && msg == WM_APP) { self->command = unsigned(w); return 0; }
        return DefWindowProcW(h, msg, w, l);
    }

    void refresh() {
        const auto& f = proxy.frame;
        std::wstring info = f.stage == Stage::Results ? L"Game over" :
            f.round ? L"Round " + std::to_wstring(f.round) : L"Setup";
        info += L"    " + wide(f.active).substr(0, 25);
        info += L"\r\nHistory  " + std::to_wstring(history.position) + L" / " +
                std::to_wstring(history.lines.size()) + L"     " + slot + L"\r\n" + notice;
        SetWindowTextW(status, info.c_str());
    }

    void handle(unsigned action) {
        switch (action) {
        case Save:
            if (history.save()) {
                slot = L"Saved at " + std::to_wstring(history.position);
                notice = L"Save complete";
            } else notice = L"Save failed. Check folder permissions or size.";
            return;
        case Load:
            if (!history.load()) {
                notice = L"Save missing, damaged or incompatible.";
                return;
            }
            slot = L"Saved at " + std::to_wstring(history.position);
            notice = L"Loaded";
            break;
        case Undo:
            if (!history.position) { notice = L"Already at start"; return; }
            --history.position;
            notice = L"Undone";
            break;
        case Redo:
            if (history.position == history.lines.size()) { notice = L"Nothing to redo"; return; }
            ++history.position;
            notice = L"Redone";
            break;
        case NewGame: {
            History fresh;
            if (fresh.seed == history.seed) ++fresh.seed;
            history = std::move(fresh);
            notice = L"New game shuffled";
            break;
        }
        default: return;
        }
        extraEnters = 0;
        FlushConsoleInputBuffer(input);
        throw Restart{};
    }

    void present() {
        auto text = output.str();
        output.str({});
        if (restoring) {
            restoring = false;
            if (display) display->publish(proxy.frame);
            // Only the part following the last privacy clear can be visible.
            const auto last = text.rfind("\x1b[2J");
            if (last != std::string::npos) text.erase(0, last);
            else std::cout << "\x1b[2J\x1b[3J\x1b[H";
        }
        std::cout << text << std::flush;
        refresh();
    }

    std::string wait(bool ended) {
        present();
        if (!ended && extraEnters) {
            --extraEnters;
            std::cout << '\n' << std::flush;
            return {};
        }
        std::wstring draft;
        while (!closing) {
            DWORD result = MsgWaitForMultipleObjectsEx(1, &input, 50, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            if (result == WAIT_FAILED) throw Exit{};
            MSG msg{};
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
                if (command) {
                    handle(std::exchange(command, 0));
                    refresh();
                }
            }
            if (result != WAIT_OBJECT_0 || closing) continue;
            INPUT_RECORD event{};
            DWORD count{};
            if (!ReadConsoleInputW(input, &event, 1, &count)) throw Exit{};
            if (ended || !count || event.EventType != KEY_EVENT) continue;
            const auto& key = event.Event.KeyEvent;
            if (!key.bKeyDown) continue;
            const wchar_t c = key.uChar.UnicodeChar;
            if (c == L'\r' || c == L'\n') {
                std::cout << '\n' << std::flush;
                if (key.wRepeatCount > 1) extraEnters = key.wRepeatCount - 1;
                return utf8(draft);
            }
            for (int i = 0; i < key.wRepeatCount; ++i) {
                if (c == L'\b' && !draft.empty()) {
                    const bool full = draft.back() >= 0x2e80;
                    draft.pop_back();
                    std::cout << (full ? "\b \b\b \b" : "\b \b") << std::flush;
                } else if (c >= L' ' || c == L'\t') {
                    draft += c;
                    DWORD written;
                    WriteConsoleW(GetStdHandle(STD_OUTPUT_HANDLE), &c, 1, &written, nullptr);
                }
            }
        }
        throw Exit{};
    }

    int_type underflow() override {
        if (consumed < history.position) {
            line = history.lines[consumed];
            output << line << '\n';
        } else {
            line = wait(false);
            history.submit(line);
            notice = L"Ready";
        }
        ++consumed;
        line += '\n';
        setg(line.data(), line.data(), line.data() + line.size());
        return traits_type::to_int_type(*gptr());
    }

public:
    bool open() {
        WNDCLASSW wc{};
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = L"CodexRecording";
        wc.lpfnWndProc = procedure;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = GetSysColorBrush(COLOR_BTNFACE);
        RegisterClassW(&wc);
        panel = CreateWindowW(wc.lpszClassName, L"Recording Controller",
            WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, CW_USEDEFAULT, CW_USEDEFAULT,
            450, 200, nullptr, nullptr, wc.hInstance, this);
        if (!panel) return false;
        const wchar_t* labels[] = {L"Undo", L"Redo", L"Save", L"Load", L"New Game"};
        for (int i = 0; i < 5; ++i)
            CreateWindowW(L"BUTTON", labels[i], WS_CHILD | WS_VISIBLE, 8 + i*84, 8, 82, 34,
                panel, reinterpret_cast<HMENU>(INT_PTR(i+1)), wc.hInstance, nullptr);
        status = CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_NOPREFIX,
            10, 54, 410, 94, panel, nullptr, wc.hInstance, nullptr);
        ShowWindow(panel, SW_SHOWNOACTIVATE);
        return status != nullptr;
    }

    ~Controller() {
        observer = display;
        if (panel) DestroyWindow(panel);
    }

    int loop(Play play) {
        proxy.publish = [this](const Snapshot& frame) {
            if (!restoring && display) display->publish(frame);
        };
        observer = &proxy;
        while (!closing) {
            consumed = 0;
            setg(nullptr, nullptr, nullptr);
            proxy.frame = Snapshot{};
            output.str({});
            std::mt19937 rng(history.seed);
            std::istream stream(this);
            // Propagate the restart through both getline and formatted extraction.
            stream.exceptions(std::ios::badbit);
            try {
                play(rng, stream, output);
                wait(true);
            } catch (const Restart&) {
                restoring = true;
            } catch (const Exit&) {
                break;
            }
        }
        return 0;
    }
};
} // namespace

void stop() { closing = true; }

int run(Play play) {
    Controller controller;
    return controller.open() ? controller.loop(play) : 1;
}
} // namespace recording


