#include "alloc.h"

void* smalloc(size_t size) {
    if (size == 0) return NULL;

    void* p = malloc(size);

    if (!p) return NULL;

    return p;
}

void* scalloc(size_t nmemb, size_t size) {
    if (nmemb == 0 || size == 0) return NULL;
    if (nmemb > SIZE_MAX / size) return NULL;

    return calloc(nmemb, size);
}

void* srealloc(void* ptr, size_t size) {
    if (size == 0) {
        free(ptr);
        return NULL;
    }

    void* newp = realloc(ptr, size);
    if (!newp) return NULL;

    return newp;
}

void sfree(void* ptr) {
    free(ptr);
}