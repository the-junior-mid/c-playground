#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "status.h"


#ifndef MID_VECTOR_H
#define MID_VECTOR_H

#define VEC_INIT_CAP 128

// A Vector that will dynamically resize to fit its contents. The data is always 0 initialized.
typedef struct {
    // The pointer for the vector
    void *items;
    // The total capacity of the vector
    size_t cap;
    // The size of the elements
    size_t elem_size;
    // The current length of the vector
    size_t len;
} vector;

/// @brief Construct a `vector` from the given array.
/// @param a The array to convert into a `vector`. If @p a is NULL, then no allocation occurs, and cap == len == 0.
/// @param len The length of the array. If len == 0, then no allocation occurs, and cap == len == 0.
/// @return 
vector vec_new(const void *a, size_t len, size_t elem_size);

// Free the allocated vector memory
void vec_destroy(vector *v);

// Resize the vector to accomodate the new cap
int vec_realloc(vector *v, size_t new_size);

size_t vec_len(const vector *v);

size_t vec_cap(const vector *v);

bool vec_is_empty(const vector *v);

void vec_print_int(const vector *v);

// Casts each element to an int *. Only for debugging tests.
void vec_print_items(const vector *v);

// Casts each element to an char *. Only for debugging tests.
void vec_print_char(const vector *v);

// Add an element to the end of the vector
int vec_push(vector *v, const void *item);

// Remove an element from the end of the vector and place it in `out`
int vec_pop(vector *v, void *out);

// Extend the vector with the given vector
int vec_extend(vector *v, const vector *ext);

// Extend the vector with the given array with the same data type. The size of the elements in `ext` must
// match the size of the elements in `v`; otherwise undefined behavior can occur.
int vec_extend_with_array(vector *v, const void *ext, size_t len);

/// @brief Insert @p item at @p index, shifting all other elements to the right. This will trigger a reallocation if `vector` length plus @p ext_len is >= capacity.
/// @param[in,out] v The `vector` to modifyt. Must be initialized.
/// @param[in] index Position to insert at, must be in the range [0, len).
/// @param[in] item  Pointer to the item to copy into the `vector`. Must be the same size as existing elements.
/// @return `MID_OK` on success.
/// @return `MID_ERR_RANGE` if @p index is greater than `vector` length.
/// @return `MID_ERR_NOMEM` if growing the buffer fails. @p v is unchanged.
int vec_insert(vector *v, size_t index, const void *item);

/// @brief Insert an array into the `vector`, shifting existing elements to the right. This will trigger a reallocation if @p ext does not fit in the existing buffer.
/// @param[in,out] v   The `vector` to modifyt. Must be initialized.
/// @param[in] index   Position to insert at, must be in the range [0, len).
/// @param[in] ext     Pointer to the array to add into the `vector`.
/// @param[in] ext_len The length of @p ext.
/// @return `MID_OK` on success.
/// @return `MID_ERR_RANGE` if @p index is greater than `vector` length.
/// @return `MID_ERR_NOMEM` if growing the buffer fails. @p v is unchanged.
int vec_insert_ext(vector *v, size_t index, const void *ext, size_t ext_len);

// Remove the item at the specified index, shifting all other elements to the left, and placing the value of the removed item in `out`
int vec_remove(vector *v, size_t index, void *out);

// Get a reference to the item at index
int vec_get(const vector *v, size_t index, void *out);

// Reverse the order of the vector in place
int vec_reverse(vector *v);

// Swap the two values at the given indexes
int vec_swap(vector *v, size_t index1, size_t index2);

/// @brief Swap the item at @p index with the last item in @p v and remove it, placing the result in @p out.
/// @param v 
/// @param index 
/// @param item 
/// @return 
int vec_swap_remove(vector *v, size_t index, void *out);

// Set the length of the vector to 0. Everything else is untouched, meaning the underlying data is still in the allocated buffer.
void vec_clear(vector *v);

#endif