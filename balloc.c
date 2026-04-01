#include <dlfcn.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

#include "balloc.h"

#define BALLOC_VERSION "1.2.2"

static void *(*_b_malloc)(size_t) = NULL;
static void (*_b_free)(void *) = NULL;
static void *(*_b_realloc)(void *, size_t) = NULL;
static void *(*_b_calloc)(size_t, size_t) = NULL;

static void balloc_init();

typedef struct {
  size_t total_allocations;
  size_t total_bytes_allocated;
} balloc_stats_t;

static balloc_stats_t _stats = {0};

static void *_last_ptr = NULL;
static size_t _last_size = 0;

#define MAGICAL_NUMBER 1

static void cosmalloc_init(void) { balloc_init(); }

static void check_memory(void) {
  if (!_last_ptr || _last_size == 0)
    return;
  if ((rand() % MAGICAL_NUMBER) != 0)
    return;

  uint8_t *target = (uint8_t *)_last_ptr + (rand() % _last_size);
  *target ^= (1 << (rand() % 8));
}

void *malloc(size_t size) {
  if (!_b_malloc)
    balloc_init();

  void *ptr = _b_malloc(size);

  check_memory();

  _last_ptr = ptr;
  _last_size = size;

  _stats.total_allocations++;
  _stats.total_bytes_allocated += size;
  return ptr;
}

void free(void *ptr) {
  if (!_b_free)
    balloc_init();
  _b_free(ptr);
}

void *realloc(void *ptr, size_t size) {
  if (!_b_realloc)
    balloc_init();
  return _b_realloc(ptr, size);
}

void *calloc(size_t nmemb, size_t size) {
  if (!_b_calloc)
    balloc_init();

  void *ptr = _b_calloc(nmemb, size);

  _stats.total_allocations++;
  _stats.total_bytes_allocated += nmemb * size;

  check_memory();

  return ptr;
}

static void balloc_init(void) {
  _b_malloc = dlsym(RTLD_NEXT, "malloc");
  _b_free = dlsym(RTLD_NEXT, "free");
  _b_realloc = dlsym(RTLD_NEXT, "realloc");
  _b_calloc = dlsym(RTLD_NEXT, "calloc");
}

void *b_malloc(size_t size) { return malloc(size); }
void b_free(void *ptr) { free(ptr); }
void *b_realloc(void *ptr, size_t size) { return realloc(ptr, size); }
void *b_calloc(size_t nmemb, size_t size) { return calloc(nmemb, size); }
