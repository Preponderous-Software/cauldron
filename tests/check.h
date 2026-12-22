// A minimal test harness: CHECK records a failure and keeps going, and main()
// prints the counts and returns 1 if anything failed (0 if not), so ctest
// reports every broken expectation at once.
#pragma once

#include <cstdio>

namespace cauldron_test {
inline int failures = 0;
inline int checks = 0;
}  // namespace cauldron_test

#define CHECK(cond)                                                                 \
    do {                                                                            \
        ++cauldron_test::checks;                                                    \
        if (!(cond)) {                                                              \
            ++cauldron_test::failures;                                              \
            std::fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
        }                                                                           \
    } while (0)

#define TEST_MAIN_END()                                                                       \
    std::printf("%d checks, %d failed\n", cauldron_test::checks, cauldron_test::failures);  \
    return cauldron_test::failures == 0 ? 0 : 1
