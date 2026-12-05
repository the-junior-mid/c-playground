#include <assert.h>
#include "vector.h"


vector vec_new(const void *a, size_t len, size_t elem_size) {
    vector w = {0};
    w.elem_size = elem_size;
    if (a == NULL || len == 0) return w;
    w.items = calloc(len, elem_size);
    assert(w.items != NULL);
    memcpy((unsigned char*)w.items, (unsigned char *)a, len * elem_size);
    w.cap = w.len = len;

    return w;
}

int vec_realloc(vector *v, size_t new_size) {
    size_t old_size = v->cap;
    void *tmp = realloc(v->items, new_size * v->elem_size);
    if (tmp == NULL) return MID_ERR_NOMEM;
    v->cap = new_size;
    // Zero out any newly added memory
    if (new_size > old_size) {
        memset((unsigned char *)tmp + (old_size * v->elem_size), 0, (new_size - old_size) * v->elem_size);
    }
    v->items = tmp;
    return MID_OK;
}

int _vec_reserve(vector *v, size_t new_cap) {
    if (new_cap > v->cap) {
        size_t old_cap = v->cap;
        if (v->cap == 0) v->cap = VEC_INIT_CAP;
        while (v->cap < new_cap) {
            v->cap *= 2;
        }
        void *tmp = realloc(v->items, v->elem_size * v->cap);
        if (tmp == NULL) return MID_ERR_NOMEM;
        // Zero out any newly added memory
        if (new_cap > old_cap) {
            memset((unsigned char *)tmp + (old_cap * v->elem_size), 0, (new_cap - old_cap) * v->elem_size);
        }
        v->items = tmp;
    }

    return MID_OK;
}

// Get the address for index
void * _vec_slot(const vector *v, size_t index) {
    return (unsigned char *)v->items + (index * v->elem_size);
}

// Free the allocated vector memory
void vec_destroy(vector *v) {
    if (v->cap == 0 || v == NULL) {
        return;
    }
    free(v->items);
    v->items = NULL;
    v->cap = 0;
    v->len = 0;
    v->elem_size = 0;
}

size_t vec_len(const vector *v) {
    return v->len;
}

size_t vec_cap(const vector *v) {
    return v->cap;
}

bool vec_is_empty(const vector *v) {
    return v->len == 0;
}

// Casts each element to an int. Only for debugging tests.
void vec_print_int(const vector *v) {
    printf("[");
    for (size_t i = 0; i < v->len; i++) {
        printf("%d", *(int *)_vec_slot(v, i));
        if (i + 1 < v->len) {
            printf(", ");
        }
    }
    printf("]\n");
}

// Casts each element to an int *. Only for debugging tests.
void vec_print_items(const vector *v) {
    printf("[");
    for (size_t i = 0; i < v->len; i++) {
        printf("%p", (int *)_vec_slot(v, i));
        if (i + 1 < v->len) {
            printf(", ");
        }
    }
    printf("]\n");
}

// Casts each element to an char *. Only for debugging tests.
void vec_print_char(const vector *v) {
    printf("[");
    for (size_t i = 0; i < v->len; i++) {
        printf("'%c'", *(char *)_vec_slot(v, i));
        if (i + 1 < v->len) {
            printf(", ");
        }
    }
    printf("]\n");
}

// Add an element to the end of the vector
int vec_push(vector *v, const void *item) {
    int ret = _vec_reserve(v, v->len + 1);
    if (ret != 0) return ret;
    memcpy(_vec_slot(v, v->len), item, v->elem_size);
    v->len += 1;
    return MID_OK;
}

// Remove an element from the end of the vector and place it in `out`
int vec_pop(vector *v, void *out) {
    if (v->len == 0) {
        return MID_ERR_EMPTY;
    }
    if (out != NULL) memcpy(out, _vec_slot(v, v->len - 1), v->elem_size);

    v->len--;

    return MID_OK;
}

// Extend the vector with the given vector
int vec_extend(vector *v, const vector *ext) {
    // Check the elements are at least the same size
    if (v->elem_size != ext->elem_size) {
        return MID_ERR_INVALID_SIZE;
    }
    // Check if the ext will fit in the current vector, if not, then realloc to the combined size
    int ret = _vec_reserve(v, v->len + ext->len);
    if (ret != 0) return ret;

    // Place contents of ext into vector
    memcpy(_vec_slot(v, v->len), ext->items, ext->len * v->elem_size);
    v->len += ext->len;

    return MID_OK;
}

// Extend the vector with the given array with the same data type. The size of the elements in `ext` must
// match the size of the elements in `v`; otherwise undefined behavior can occur.
int vec_extend_with_array(vector *v, const void *ext, size_t len) {
    // Check if the ext will fit in the current vector, if not, then realloc to the combined size
    int ret = _vec_reserve(v, v->len + len);
    if (ret != 0) return ret;

    // Place contents of ext into vector
    memcpy(_vec_slot(v, v->len), ext, len * v->elem_size);
    v->len += len;

    return MID_OK;
}

// Insert the given item at the specified index, shifting all other elements to the right
int vec_insert(vector *v, size_t index, const void *item) {
    if (index >= v->len) {
        return MID_ERR_RANGE;
    }
    int ret = _vec_reserve(v, v->len + 1);
    if (ret != 0) return ret;

    void *tmp = _vec_slot(v, index);
    memmove(_vec_slot(v, index + 1), _vec_slot(v, index), (v->len - index) * v->elem_size);
    memcpy(tmp, item, v->elem_size);
    v->len++;

    return MID_OK;
}

int vec_insert_ext(vector *v, size_t index, const void *ext, size_t ext_len) {
    if (index > v->len) {
        return MID_ERR_RANGE;
    }
    int ret = _vec_reserve(v, v->len + ext_len);
    if (ret != 0) return ret;

    // Move the elements at the given index so the ext can fit
    memmove(_vec_slot(v, index + ext_len), _vec_slot(v, index), (v->len - index) * v->elem_size);
    // Now copy the ext into place
    memcpy(_vec_slot(v, index), ext, (ext_len) * v->elem_size);
    v->len += ext_len;

    return MID_OK;
}

// Remove the item at the specified index, shifting all other elements to the left, and placing the value of the removed item in `out`
int vec_remove(vector *v, size_t index, void *out) {
    if (v->len == 0) {
        return MID_ERR_EMPTY;
    }
    if (index >= v->len) {
        return MID_ERR_RANGE;
    }
    if (out != NULL) memcpy(out, _vec_slot(v, index), v->elem_size);
    memmove(_vec_slot(v, index), _vec_slot(v, index + 1), (v->len - index) * v->elem_size);
    v->len--;
    return MID_OK;
}

// Get a reference to the item at index
int vec_get(const vector *v, size_t index, void *out) {
    if (out == NULL) return MID_ERR_NULL;
    if (v == NULL) return MID_ERR_NULL;
    if (v->len == 0) return MID_ERR_EMPTY;
    if (index >= v->len) return MID_ERR_RANGE;

    memcpy(out, _vec_slot(v, index), v->elem_size);

    return MID_OK;
}

// Reverse the order of the vector in place
int vec_reverse(vector *v) {
    void *tmp = malloc(v->elem_size);
    if (tmp == NULL) return MID_ERR_NOMEM;
    // Index from the beginning and end of the vector, once i==k the middle has been reached and can stop
    if (v->len <= 1) {
        return MID_OK;
    }
    size_t k = v->len - 1;
    size_t i = 0;
    while (i < k) {
        memmove(tmp, _vec_slot(v, i), v->elem_size);
        memmove(_vec_slot(v, i), _vec_slot(v, k), v->elem_size);
        memmove(_vec_slot(v, k), tmp, v->elem_size);
        i++;
        k--;
    }

    return MID_OK;
}

// Swap the two values at the given indexes
int vec_swap(vector *v, size_t index1, size_t index2) {
    if (index1 >= v->len) {
        return MID_ERR_RANGE;
    }
    if (index2 >= v->len) {
        return MID_ERR_RANGE;
    }
    void *tmp = malloc(v->elem_size);
    memmove(tmp, _vec_slot(v, index1), v->elem_size);
    memmove(_vec_slot(v, index1), _vec_slot(v, index2), v->elem_size);
    memmove(_vec_slot(v, index2), tmp, v->elem_size);

    return MID_OK;
}

int vec_swap_remove(vector *v, size_t index, void *out) {
    if (index >= v->len) {
        return MID_ERR_RANGE;
    }

    if (out != NULL) memcpy(out, _vec_slot(v, index), v->elem_size);

    memmove(_vec_slot(v, index), _vec_slot(v, v->len - 1), v->elem_size);
    v->len--;
    return MID_OK;
}

// Set the length of the vector to 0. Everything else is untouched, meaning the underlying data is still in the allocated buffer.
void vec_clear(vector *v) {
    v->len = 0;
}