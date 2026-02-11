#ifndef ALLOC_H
#define ALLOC_H

#include <stdlib.h>
#include <string.h>
#include <limits.h>

void* smalloc(size_t size);
void* scalloc(size_t nmemb, size_t size);
void* srealloc(void* ptr, size_t size);
void sfree(void* ptr);

#endif