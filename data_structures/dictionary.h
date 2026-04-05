#ifndef DICTIONARY_H
#define DICTIONARY_H

#include "../types.h"
#include "./dyn_array.h"

#define DICTIONARY_BUCKET_COUNT 73

#define DICTIONARY(K, V, N)                                \
  typedef struct N_##Node_s {                              \
    K key;                                                 \
    V value;                                               \
  } N##_Node;                                              \
  DYN_ARRAY(N##_Node, N##_DictionaryBucket)                \
                                                           \
  typedef N##_DictionaryBucket N[DICTIONARY_BUCKET_COUNT]; \
                                                           \
  V N##_Lookup(N* dict, K key, bool* found);               \
  void N##_Add(N* dict, K key, V value, bool* success);

#define DICTIONARY_IMPLEMENT(K, V, N, HASH_FUNC, COMPARE_FUNC)         \
  V N##_Lookup(N* const dict, const K key, bool* const found) {        \
    V result = (V){0};                                                 \
    if (found != nullptr) *found = false;                              \
                                                                       \
    const u64 key_hash = HASH_FUNC(key);                               \
    const u64 bucket = key_hash % DICTIONARY_BUCKET_COUNT;             \
    for (u32 i = 0; dict != nullptr && i < (*dict)[bucket].len; i++) { \
      if (!(COMPARE_FUNC((*dict)[bucket].elems[i].key, key))) {        \
        if (found != nullptr) *found = true;                           \
        result = (*dict)[bucket].elems[i].value;                       \
        break;                                                         \
      }                                                                \
    }                                                                  \
                                                                       \
    return result;                                                     \
  }                                                                    \
                                                                       \
  void N##_Add(N* dict, K key, V value, bool* success) {               \
    if (dict == nullptr) {                                             \
      if (success != nullptr) *success = false;                        \
      return;                                                          \
    }                                                                  \
                                                                       \
    const u64 key_hash = HASH_FUNC(key);                               \
    const u64 bucket = key_hash % DICTIONARY_BUCKET_COUNT;             \
    for (u32 i = 0; i < (*dict)[bucket].len; i++) {                    \
      if (!(COMPARE_FUNC((*dict)[bucket].elems[i].key, key))) {        \
        if (success != nullptr) *success = false;                      \
        return;                                                        \
      }                                                                \
    }                                                                  \
                                                                       \
    N##_Node new_node = {.key = key, .value = value};                  \
    if (success != nullptr) *success = true;                           \
    DYN_ARRAY_APPEND((*dict)[bucket], new_node);                       \
                                                                       \
    return;                                                            \
  }

#endif
