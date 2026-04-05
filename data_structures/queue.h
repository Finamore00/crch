#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h>

#define QUEUE(T, N)                 \
  typedef struct {                  \
    T* items;                       \
    size_t len;                     \
    size_t cap;                     \
    size_t read_pos;                \
  } N;                              \
  void N##_Queue(N* queue, T elem); \
  T N##_Dequeue(N* queue);

#define QUEUE_IMPLEMENT(T, N)                               \
  void N##_Queue(N* const q, const T elem) {                \
    if (q == nullptr) return;                               \
                                                            \
    if (q->len >= q->cap) {                                 \
      q->cap = q->cap == 0 ? 256 : q->cap * 2;              \
      T* new_buff = malloc(sizeof(T) * q->cap);             \
      if (new_buff == nullptr) exit(1);                     \
                                                            \
      for (u32 i = 0; i < q->len; i++)                      \
        new_buff[i] = q->items[(q->read_pos + i) % q->len]; \
                                                            \
      if (q->items != nullptr) free(q->items);              \
      q->items = new_buff;                                  \
      q->read_pos = 0;                                      \
    }                                                       \
    q->items[(q->read_pos + q->len++) % q->cap] = elem;     \
    return;                                                 \
  }                                                         \
                                                            \
  T N##_Dequeue(N* const q) {                               \
    if (q == nullptr || q->len <= 0) return (T){0};         \
                                                            \
    T result = q->items[q->read_pos];                       \
    q->len -= 1;                                            \
    q->read_pos = (q->read_pos + 1) % q->cap;               \
                                                            \
    return result;                                          \
  }

#endif
