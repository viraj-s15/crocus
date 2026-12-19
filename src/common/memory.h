#ifndef CROCUS_COMMON_MEMORY_H
#define CROCUS_COMMON_MEMORY_H

#include "errors.h"
#include <stddef.h>
#include <stdint.h>

status crocus_malloc(int64_t count, size_t elementSize, const char *label,
                     void **out);

#endif
