#ifndef ARRAY_H
#define ARRAY_H

#include "common/errors.h"
#include <stdint.h>

typedef struct Buffer {
  float *storage;
  int64_t rc;
  int64_t elementCount;
} buffer;

typedef struct Array {
  buffer *buf;
  int ndim;
  int64_t *shape;
  int64_t *strides;
  int64_t offset;
} array;

status buffer_create(int64_t elementCount, float *storage, buffer **buf);

#endif
