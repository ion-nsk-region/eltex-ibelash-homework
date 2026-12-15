#include "common.h"

void cleanup_buffer(void *arg) {
  if (NULL != arg) free(arg);
}
