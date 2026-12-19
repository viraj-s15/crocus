#include "array.h"
#include "common/errors.h"
#include "common/memory.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

status buffer_create(const int64_t elementCount, float *storage, buffer **buf) {
  if (elementCount <= 0 || storage == NULL || buf == NULL) {
    return INVALID_ARGUMENT;
  }

  void *tmp = NULL;
  void *tmpBuf = NULL;
  status s;

  s = crocus_malloc(elementCount, sizeof(float), "buffer_create: storage",
                    &tmp);
  if (s != OK) {
    goto cleanup;
  }

  s = crocus_malloc(1, sizeof(buffer), "buffer_create: buffer struct", &tmpBuf);
  if (s != OK) {
    goto cleanup;
  }

  memcpy(tmp, storage, (size_t)elementCount * sizeof(float));

  buffer *returnBuffer = (buffer *)tmpBuf;
  returnBuffer->elementCount = elementCount;
  returnBuffer->storage = tmp;
  returnBuffer->rc = 1;
  *buf = returnBuffer;
  return OK;

cleanup:
  free(tmpBuf); // last allocated pointed would be freed first
  free(tmp);
  return s;
}
