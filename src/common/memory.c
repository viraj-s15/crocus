#include "memory.h"
#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

status crocus_malloc(int64_t count, size_t elementSize, const char *label,
                     void **out) {
  if (count <= 0 || elementSize == 0 || out == NULL) {
    fprintf(stderr,
            "%s: invalid allocation of %" PRId64 " elements of %zu bytes\n",
            label, count, elementSize);
    return INVALID_ARGUMENT;
  }

  if ((uint64_t)count > SIZE_MAX / elementSize) {
    fprintf(stderr, "%s: %" PRId64 " elements of %zu bytes overflows size_t\n",
            label, count, elementSize);
    return INVALID_ARGUMENT;
  }

  size_t bytes = (size_t)count * elementSize;
  void *p = malloc(bytes);
  if (p == NULL) {
    fprintf(stderr, "%s: failed to allocate %zu bytes: %s\n", label, bytes,
            strerror(errno));
    return MEMORY_ALLOCATION_FAILED;
  }

  *out = p;
  return OK;
}
