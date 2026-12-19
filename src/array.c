/* N - dimensional array - similar to numpy */
#include "array.h"
#include "common/errors.h"
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

status buffer_create(const int64_t elementCount, float *storage, buffer **buf) {
  if (elementCount <= 0 || storage == NULL || buf == NULL) {
    return INVALID_ARGUMENT;
  }

  size_t storageSize = elementCount * sizeof(float);

  void *tmp = malloc(storageSize);

  if (tmp == NULL) {
    perror("buffer_create");
    return MEMORY_ALLOCATION_FAILED;
  }

  void *tmpBuf = malloc(sizeof(buffer));
  if (tmpBuf == NULL) {
    perror("buffer_create");
    free(tmp);
    return MEMORY_ALLOCATION_FAILED;
  }

  buffer *returnBuffer = (buffer *)tmpBuf;

  memcpy(tmp, storage, storageSize);

  returnBuffer->elementCount = elementCount;
  returnBuffer->storage = tmp;
  returnBuffer->rc = 1;
  *buf = returnBuffer;
  return OK;
}
