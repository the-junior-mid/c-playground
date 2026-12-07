#include <assert.h>
#include <stddef.h>
#include <string.h>
#include <stdalign.h>
#include "arena.h"
#include "status.h"


bool _arena_power_of_two(uintptr_t ptr) {
    return (ptr & (ptr - 1)) == 0;
}

Arena arena_new(size_t size) {
    Arena a = {0};
    void *tmp = malloc(size);
    assert(tmp != NULL && "out of memory");
    memset(tmp, 0, size);
    a.base = tmp;
    a.len = size;
    a.offset = 0;

    return a;
}

void *arena_alloc(Arena *a, size_t size) {
    assert(a != NULL);
    size_t align = alignof(max_align_t);
    size_t offset = (a->offset + align - 1) & ~(align - 1);
    // Check there is room for the allocation
    if (offset > a->len || size > a->len - offset) return NULL;
    // Add allocation to the offset
    a->offset = offset + size;

    return a->base + offset;
}

void arena_free(Arena *a) {
    a->offset = 0;
}

void arena_destroy(Arena *a) {
    free(a->base);
    a->base = NULL;
    a->len = 0;
    a->offset = 0;
}