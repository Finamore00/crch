#ifndef DYN_ARRAY_H
#define DYN_ARRAY_H

#include <stdlib.h>
#include <string.h>

#define DYN_ARRAY(T, N) \
  typedef struct {      \
    T* elems;           \
    size_t len;         \
    size_t cap;         \
  } N;

#define DYN_ARRAY_APPEND(A, E)                              \
  do {                                                      \
    if (A.len >= A.cap) {                                   \
      A.cap = A.cap == 0 ? 256 : A.cap * 2;                 \
      A.elems = realloc(A.elems, sizeof(*A.elems) * A.cap); \
    }                                                       \
    A.elems[A.len++] = E;                                   \
  } while (false)

#define DYN_ARRAY_REMOVE(A, P)                                                 \
  do {                                                                         \
    if (P >= A.len) break;                                                     \
                                                                               \
    memmove(&A.elems[P], &A.elems[P + 1], sizeof(*A.elems) * (A.len - 1 - P)); \
    A.len--;                                                                   \
  } while (false)

#endif
