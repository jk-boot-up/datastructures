/**
 * A tiny test harness: RUN(test) runs one test function, CHECK(condition) records a failure.
 *
 * Written by hand so the course needs no test library. A failed check prints the file, line and
 * condition; main returns 1 if any check failed, which makes `make test` fail.
 */
#ifndef CHECK_HPP
#define CHECK_HPP

#include <cstdio>
#include <iostream>

extern int check_tests;
extern int check_failures;

#define CHECK(...) \
    do { \
        if (!(__VA_ARGS__)) { \
            check_failures++; \
            std::cout << "FAILED " << __FILE__ << ':' << __LINE__ << ": " << #__VA_ARGS__ << '\n'; \
        } \
    } while (0)

/** Checks that two values are equal, and prints both when they are not. */
template <typename A, typename E>
void check_equal(const A &actual, const E &expected, const char *what, const char *file, int line) {
    if (!(actual == expected)) {
        check_failures++;
        std::cout << "FAILED " << file << ':' << line << ": " << what << " is " << actual
                  << ", expected " << expected << '\n';
    }
}

#define CHECK_EQ(actual, expected) check_equal((actual), (expected), #actual, __FILE__, __LINE__)

/** Checks that an expression throws the given exception type. */
#define CHECK_THROWS(expression, exception) \
    do { \
        bool thrown_ = false; \
        try { \
            (void) (expression); \
        } catch (const exception &) { \
            thrown_ = true; \
        } \
        if (!thrown_) { \
            check_failures++; \
            std::cout << "FAILED " << __FILE__ << ':' << __LINE__ << ": " << #expression \
                      << " did not throw " << #exception << '\n'; \
        } \
    } while (0)

#define RUN(test) \
    do { \
        check_tests++; \
        test(); \
    } while (0)

#endif
