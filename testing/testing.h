#ifndef TESTING_H
#define TESTING_H

#include "../messages/messages.h"

static inline void __err_ctr_check(int* const err_counter) {
  if (err_counter) {
    *err_counter += 1;
  }
}

#define TEST_ASSERT(CTR_PTR, COND, MSG_FMT, ...)                   \
  do {                                                             \
    if (!(COND)) {                                                 \
      MSG_PRINT_ERROR("\tFailed test with message: " MSG_FMT "\n", \
                      ##__VA_ARGS__);                              \
      __err_ctr_check(CTR_PTR);                                    \
    }                                                              \
  } while (false)

#endif
