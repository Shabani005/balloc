#pragma once

#include <stddef.h>

void *b_malloc(size_t size);
void b_free(void *ptr);
void *b_realloc(void *ptr, size_t size);
void *b_calloc(size_t nmemb, size_t size);
void b_print_stats(void);
