#ifndef MESSAGES_H
#define MESSAGES_H

#include <stdio.h>

#define MSG_PRINT_INFO(MSG, ...) \
  printf("\x1B[1;32m" MSG "\x1B[0m", ##__VA_ARGS__)
#define MSG_PRINT_WARNING(MSG, ...) \
  printf("\x1B[1;33m" MSG "\x1B[0m", ##__VA_ARGS__)
#define MSG_PRINT_ERROR(MSG, ...) \
  printf("\x1B[1;31m" MSG "\x1B[0m", ##__VA_ARGS__)

#endif
