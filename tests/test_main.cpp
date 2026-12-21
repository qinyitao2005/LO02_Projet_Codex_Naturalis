#include "test_framework.h"

#include <cstddef>
#include <exception>
#include <iostream>

namespace testing {

std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

bool registerTest(const char* name, void (*run)()) {
    registry().push_back({name, run});
    return true;
}

int failures = 0;

void reportFailure(const char* file, int line, const std::string& message) {
    ++failures;
    std::cerr << file << ':' << line << ": CHECK failed: " << message << '\n';
}

} // namespace testing

int main() {
    std::size_t failedTests = 0;
    for (const auto& test : testing::registry()) {
        const int before = testing::failures;
        std::cout << "[ RUN  ] " << test.name << std::endl;
        try {
            test.run();
        } catch (const std::exception& error) {
            testing::reportFailure(__FILE__, __LINE__,
                                   std::string("uncaught exception: ") + error.what());
        } catch (...) {
            testing::reportFailure(__FILE__, __LINE__, "uncaught non-std exception");
        }
        if (testing::failures == before) {
            std::cout << "[  OK  ] " << test.name << '\n';
        } else {
            ++failedTests;
            std::cout << "[ FAIL ] " << test.name << '\n';
        }
    }
    std::cout << testing::registry().size() << " tests, " << failedTests << " failed.\n";
    return testing::failures == 0 ? 0 : 1;
}
