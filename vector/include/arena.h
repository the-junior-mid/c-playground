#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>


#ifndef MID_ALLOC_H
#define MID_ALLOC_H

#define SYSTEM_ALIGNMENT alignof(max_align_t)

typedef struct {
    unsigned char *base;
    size_t len;
    size_t offset;
} Arena;

/// @brief Create a memory `Arena` with the specified @p size.
/// @param[in] size The size, in bytes, for the created `Arena`.
/// @return `Arena`
Arena arena_new(size_t size);

/// @brief Allocate memory within @p a.
/// @param a 
/// @param size 
/// @return 
void *arena_alloc(Arena *a, size_t size);

/// @brief Set the offset and len to 0. Allows for Arena to be reused.
/// @param[in, out] a The `Arena` to free. 
void arena_free(Arena *a);

/// @brief Free the memory backing the given Arena.
/// @param[in, out] a The Arena to free.
void arena_destroy(Arena *a);

#endif