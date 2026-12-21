#ifndef CODEX_TEST_FRAMEWORK_H
#define CODEX_TEST_FRAMEWORK_H

#include <sstream>
#include <string>
#include <vector>

namespace testing {

struct TestCase {
    const char* name;
    void (*run)();
};

std::vector<TestCase>& registry();
bool registerTest(const char* name, void (*run)());
void reportFailure(const char* file, int line, const std::string& message);
extern int failures;

} // namespace testing

#define TEST_CASE(name)                                                                      \
    static void name();                                                                      \
    [[maybe_unused]] static const bool name##_registered =                                   \
        ::testing::registerTest(#name, &name);                                               \
    static void name()

#define CHECK(expression)                                                                    \
    do {                                                                                     \
        if (!(expression)) {                                                                 \
            ::testing::reportFailure(__FILE__, __LINE__, #expression);                       \
        }                                                                                    \
    } while (false)

#define CHECK_EQ(actual, expected)                                                           \
    do {                                                                                     \
        const auto& actualValue = (actual);                                                  \
        const auto& expectedValue = (expected);                                              \
        if (!(actualValue == expectedValue)) {                                               \
            std::ostringstream message;                                                      \
            message << #actual << " == " << #expected << " (actual: " << actualValue         \
                    << ", expected: " << expectedValue << ")";                               \
            ::testing::reportFailure(__FILE__, __LINE__, message.str());                     \
        }                                                                                    \
    } while (false)

#endif
