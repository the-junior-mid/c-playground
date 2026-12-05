#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include "vector.h"
#include "test.h"



void * get_slot(vector *v, size_t index) {
    return v->items + (index * v->elem_size);
}

int test_vec_new() {
    vector v = vec_new((int[]){1, 1, 1, 1, 1}, 5, sizeof(int));
    ASSERT_MSG(v.cap == 5, "expected capacity of 5, found %lu", v.cap);
    ASSERT_MSG(v.len == 5, "expected length of 0, found %lu", v.len);

    for (size_t i = 0; i < v.cap; i++) {
        int *val = get_slot(&v, i);
        ASSERT_MSG(*val == 1, "expected 0 at index %lu, found %d", i, *val);
        ASSERT_MSG(v.len == 5, "expected len 5, found len %lu", v.len);
    }

    vector w = vec_new(NULL, 5, sizeof(int));
    ASSERT_MSG(w.cap == 0, "expected capacity of 5, found %lu", w.cap);
    ASSERT_MSG(w.len == 0, "expected length of 0, found %lu", w.len);

    vector z = vec_new((int[]){0, 0, 0, 0}, 0, sizeof(int));
    ASSERT_MSG(z.cap == 0, "expected capacity of 0, found %lu", z.cap);
    ASSERT_MSG(z.len == 0, "expected length of 0, found %lu", z.len);

    vec_destroy(&v);
    vec_destroy(&w);
    vec_destroy(&z);

    return 0;
}

int test_vec_push() {
    vector v = vec_new(NULL, 0, sizeof(int));

    for (size_t i = 0; i < 5; i++) {
        assert(vec_push(&v, (void *)&i) == 0);
    }
    ASSERT_MSG(v.len == 5, "expected length of 2, found %lu", v.len);

    // Rest of the array should still be zero
    for (size_t i = 5; i < v.cap; i++) {
        int *val = get_slot(&v, i);
        ASSERT_MSG(*val == 0, "expected 0 at index %lu, found %d", i, *val);
    }

    // Push more than the capacity holds to force reallocation
    size_t len = v.len + 128;
    for (size_t i = 5; i < len; i++) {
        assert(vec_push(&v, (void *)&i) == 0);
    }
    ASSERT_MSG(v.len == 133, "expected length of 12, found %lu", v.len);

    for (size_t i = 1; i < v.cap; i++) {
        int *val = get_slot(&v, i);
        int expected = (i > 132) ? 0 : (int)i;
        ASSERT_MSG(*val == expected, "expected %d at index %lu, found %d", expected, i, *val);
    }

    vec_destroy(&v);

    return 0;
}

int test_vec_pop() {
    vector v = vec_new((int[]){0, 1, 2}, 3, sizeof(int));

    int out;
    assert(vec_pop(&v, &out) == 0);
    ASSERT_MSG(v.len == 2, "expected vector length to decrease");
    ASSERT_MSG(out == 2, "expected %d, found %d", 4, out);
    assert(vec_pop(&v, &out) == 0);
    ASSERT_MSG(v.len == 1, "expected vector length to decrease");
    ASSERT_MSG(out == 1, "expected %d, found %d", 3, out);
    assert(vec_pop(&v, &out) == 0);
    ASSERT_MSG(v.len == 0, "expected vector length to decrease");
    ASSERT_MSG(out == 0, "expected %d, found %d", 2, out);

    vec_destroy(&v);

    return 0;
}

int test_vec_realloc() {
    vector v= vec_new(NULL, 0, sizeof(int));

    assert(vec_realloc(&v, 10) == 0);
    ASSERT_MSG(v.len == 0, "expected vector length to remain 0, found %lu", v.len);
    ASSERT_MSG(v.cap == 10, "expected vector capacity to increase");

    // Check all data is still zero initialized
    for (size_t i = 0; i < v.cap; i++) {
        int *val = get_slot(&v, i);
        ASSERT_MSG(*val == 0, "vector was not zero initialized at index %lu", i);
    }

    // Add elements
    for (int i = 13; i < 20; i++) {
        assert(vec_push(&v, &i) == 0);
    }

    // Realloc again
    assert(vec_realloc(&v, 15) == 0);
    ASSERT_MSG(v.len == 7, "expected vector length of 7, found %lu", v.len);
    ASSERT_MSG(v.cap == 15, "expected vector capacity 15, found %lu", v.cap);

    // Ensure previous data was not overwritten
    for (size_t i = 0; i < v.cap; i++) {
        int *val = get_slot(&v, i);
        if (i < 7) {
            ASSERT_MSG(*val == 13 + (int)i, "vector was overwritten at index %lu", i);
        } else {
            ASSERT_MSG(*val == 0, "vector was not zero initialized at index %lu", i);
        }
    }

    vec_destroy(&v);

    return 0;
}

int test_vec_extend() {
    vector v1 = vec_new((int[]){0, 1, 2, 3, 4}, 5, sizeof(int));
    vector v2 = vec_new((int[]){5, 6, 7}, 3, sizeof(int));
    vector v3 = vec_new((int[]){8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24}, 16, sizeof(int));

    // Extend first vector with second
    assert(vec_extend(&v1, &v2) == 0);
    ASSERT_MSG(v1.len == 8, "expected 8, found %lu", v1.len);

    for (size_t i = 0; i < v1.len; i++) {
        int *val = get_slot(&v1, i);
        ASSERT_MSG(*val == (int)i, "expected %lu at index %lu, found %d", i, i, *val);
    }

    // Extend first vector with third
    assert(vec_extend(&v1, &v3) == 0);
    ASSERT_MSG(v1.cap >= 40, "expected v1 capacity to increase");
    ASSERT_MSG(v1.len >= 24, "expected 8, found %lu", v1.len);

    for (size_t i = 0; i < v1.len; i++) {
        int *val = get_slot(&v1, i);
        ASSERT_MSG(*val == (int)i, "expected %lu at index %lu, found %d", i, i, *val);
    }

    vec_destroy(&v1);
    vec_destroy(&v2);
    vec_destroy(&v3);

    return 0;
}

int test_vec_extend_with_array() {
    vector v1 = vec_new((int[]){0, 1, 2, 3, 4}, 5, sizeof(int));

    int v2[] = {5, 6, 7};
    size_t v2_len = 3;

    // Extend first vector with second
    assert(vec_extend_with_array(&v1, &v2, v2_len) == 0);
    ASSERT_MSG(v1.len == 8, "expected 8, found %lu", v1.len);

    for (size_t i = 0; i < v1.len; i++) {
        int *val = get_slot(&v1, i);
        ASSERT_MSG(*val == (int)i, "expected %lu at index %lu, found %d", i, i, *val);
    }

    int v3[] = {8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24};
    size_t v3_len = 17;

    // Extend first vector with third
    assert(vec_extend_with_array(&v1, &v3, v3_len) == 0);
    ASSERT_MSG(v1.cap >= 40, "expected v1 capacity to increase");
    ASSERT_MSG(v1.len >= 24, "expected 8, found %lu", v1.len);

    for (size_t i = 0; i < v1.len; i++) {
        int *val = get_slot(&v1, i);
        ASSERT_MSG(*val == (int)i, "expected %lu at index %lu, found %d", i, i, *val);
    }

    vec_destroy(&v1);

    return 0;
}

int test_vec_insert() {
    vector v = vec_new((int[]){0, 1, 2, 3, 4, 5, 6, 7}, 8, sizeof(int));

    // What the vector should look like at each stage
    int vals1[] = {11, 0, 1, 2, 3, 4, 5, 6, 7};
    int vals2[] = {11, 0, 1, 2, 3, 33, 4, 5, 6, 7};
    int vals3[] = {11, 0, 1, 2, 3, 33, 4, 5, 6, 17, 7};

    int inserted_val = 11;
    assert(vec_insert(&v, 0, (void *)&inserted_val) == 0);
    ASSERT_MSG(v.len == 9, "expected length of 9, found %lu", v.len);
    for (size_t i = 0; i < v.len; i++) {
        int *val = get_slot(&v, i);
        int expected = vals1[i];
        ASSERT_MSG(*val == expected, "expected %d, found %d", expected, *val);
    }

    inserted_val = 33;
    assert(vec_insert(&v, 5, (void *)&inserted_val) == 0);
    ASSERT_MSG(v.len == 10, "expected length of 10, found %lu", v.len);
    for (size_t i = 0; i < v.len; i++) {
        int *val = get_slot(&v, i);
        int expected = vals2[i];
        ASSERT_MSG(*val == expected, "expected %d at index %lu, found %d", expected, i, *val);
    }

    // Insert one more to force a reallocation
    inserted_val = 17;
    assert(vec_insert(&v, 9, (void *)&inserted_val) == 0);
    ASSERT_MSG(v.len == 11, "expected length of 11, found %lu", v.len);
    for (size_t i = 0; i < v.len; i++) {
        int *val = get_slot(&v, i);
        int expected = vals3[i];
        ASSERT_MSG(*val == expected, "expected %d, found %d", expected, *val);
    }

    vec_destroy(&v);

    return 0;
}

int test_vec_insert_ext() {
    vector v = vec_new((int[]){0, 1, 2, 3, 4, 5, 6, 7}, 8, sizeof(int));

    // Extensions to insert
    int ext1[] = {2, 4, 6, 8};
    int ext2[] = {3, 6, 9, 12, 15};
    int ext3[128] = {0};

    // What the vector should look like at each stage
    int vals1[] = {2, 4, 6, 8, 0, 1, 2, 3, 4, 5, 6, 7};
    int vals2[] = {2, 4, 6, 8, 0, 3, 6, 9, 12, 15, 1, 2, 3, 4, 5, 6, 7};
    int vals3[] = {2, 4, 6, 8, 0, 3, 6, 9, 12, 15, 1, 2, 3, 4, 5, 6, 7, 5, 10, 15, 20, 25};

    assert(vec_insert_ext(&v, 0, (void *)&ext1, 4) == 0);
    ASSERT_MSG(v.len == 12, "expected length of 12, found %lu", v.len);
    for (size_t i = 0; i < v.len; i++) {
        int *val = get_slot(&v, i);
        int expected = vals1[i];
        ASSERT_MSG(*val == expected, "expected %d, found %d", expected, *val);
    }

    assert(vec_insert_ext(&v, 5, (void *)&ext2, 5) == 0);
    ASSERT_MSG(v.len == 17, "expected length of 17, found %lu", v.len);
    for (size_t i = 0; i < v.len; i++) {
        int *val = get_slot(&v, i);
        int expected = vals2[i];
        ASSERT_MSG(*val == expected, "expected %d at index %lu, found %d", expected, i, *val);
    }

    // Insert one more to force a reallocation
    assert(vec_insert_ext(&v, 17, (void *)&ext3, 6) == 0);
    ASSERT_MSG(v.len == 23, "expected length of 22, found %lu", v.len);
    for (size_t i = 0; i < v.len; i++) {
        int *val = get_slot(&v, i);
        int expected = (i < 17) ? vals3[i] : 0;
        ASSERT_MSG(*val == expected, "expected %d at index %lu, found %d", expected, i, *val);
    }

    vec_destroy(&v);

    return 0;
}

int test_vec_remove() {
    vector v = vec_new((int[]){0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 11, sizeof(int));

    // What the vector should look like at each stage
    int vals1[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int vals2[] = {1, 2, 3, 4, 5, 7, 8, 9, 10};
    int vals3[] = {1, 2, 3, 4, 5, 7, 8, 9};

    int out;
    assert(vec_remove(&v, 0, (void *)&out) == 0);
    ASSERT_MSG(v.len == 10, "expected length of 10, found %lu", v.len);
    ASSERT_MSG(out == 0, "expected %d, found %d", 0, out);
    for (size_t i = 0; i < v.len; i++) {
        int *val = get_slot(&v, i);
        int expected = vals1[i];
        ASSERT_MSG(*val == expected, "expected %d, found %d", expected, *val);
    }

    assert(vec_remove(&v, 5, (void *)&out) == 0);
    ASSERT_MSG(v.len == 9, "expected length of 9, found %lu", v.len);
    for (size_t i = 0; i < v.len; i++) {
        int *val = get_slot(&v, i);
        int expected = vals2[i];
        ASSERT_MSG(*val == expected, "expected %d at index %lu, found %d", expected, i, *val);
    }

    // Insert one more to force a reallocation
    assert(vec_remove(&v, 8, (void *)&out) == 0);
    ASSERT_MSG(v.len == 8, "expected length of 8, found %lu", v.len);
    for (size_t i = 0; i < v.len; i++) {
        int *val = get_slot(&v, i);
        int expected = vals3[i];
        ASSERT_MSG(*val == expected, "expected %d, found %d", expected, *val);
    }

    vec_destroy(&v);

    return 0;
}

int test_vec_get() {
    vector v = vec_new((int[]){0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 11, sizeof(int));

    int out;
    for (size_t i = 0; i < v.len; i++) {
        assert(vec_get(&v, i, &out) == 0);
        ASSERT_MSG(out == (int)i, "expected %lu at index %lu, found %d", i, i, out);
    }

    // Try to reach out of bounds
    ASSERT_MSG(vec_get(&v, 12, &out) == MID_ERR_RANGE, "reached outside vector bounds");
    // Make sure the get did not write anything to out
    ASSERT_MSG(out == 10, "expected 10 at index 12, found %d", out);
    // Do not try to write to null
    ASSERT_MSG(vec_get(&v, 0, NULL) == MID_ERR_NULL, "wrote to null");

    vec_destroy(&v);

    return 0;
}

int test_vec_reverse() {
    vector v = vec_new((int[]){0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14}, 15, sizeof(int));

    assert(vec_reverse(&v) == 0);
    for (size_t i = 0; i < 15; i++) {
        int val = *(int *)get_slot(&v, i);
        ASSERT_MSG(val == (int)(14 - i), "expected %lu at index %lu, found %d", 14 - i, i, val);
    }

    // Second reverse should be back to normal
    assert(vec_reverse(&v) == 0);
    for (size_t i = 0; i < 15; i++) {
        int val = *(int *)get_slot(&v, i);
        ASSERT_MSG(val == (int)(i), "expected %lu at index %lu, found %d", i, i, val);
    }

    vec_destroy(&v);

    return 0;
}

int test_vec_swap() {
    vector v = vec_new((int[]){0, 1, 2, 3, 4, 5, 6 ,7 ,8, 9, 10, 11, 12, 13, 14}, 15, sizeof(int));

    // Swap with 1st index out of bounds
    ASSERT_MSG(vec_swap(&v, 16, 0) == MID_ERR_RANGE, "swapped with out of bounds index");
    // Swap with 2nd index out of bounds
    ASSERT_MSG(vec_swap(&v, 0, 16) == MID_ERR_RANGE, "swapped with out of bounds index");
    // Swap with 1st and 2nd indexes out of bounds
    ASSERT_MSG(vec_swap(&v, 17, 16) == MID_ERR_RANGE, "swapped with out of bounds index");

    // The values the vector should have after the swap
    int vals1[] = {14, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 0};
    assert(vec_swap(&v, 0, 14) == 0);
    for (size_t i = 0; i < v.len; i++) {
        int val = *(int *)get_slot(&v, i);
        ASSERT_MSG(val == vals1[i], "expected %d at index %lu, found %d", vals1[i], i, val);
    }

    // The values the vector should have after the swap
    int vals2[] = {14, 1, 2, 3, 4, 9, 6, 7, 8, 5, 10, 11, 12, 13, 0};
    assert(vec_swap(&v, 5, 9) == 0);
    for (size_t i = 0; i < v.len; i++) {
        int val = *(int *)get_slot(&v, i);
        ASSERT_MSG(val == vals2[i], "expected %d at index %lu, found %d", vals2[i], i, val);
    }

    vec_destroy(&v);

    return 0;
}

int test_vec_clear() {
    vector v = vec_new((int[]){0, 1, 2, 3, 4}, 5, sizeof(int));

    vec_clear(&v);
    ASSERT_MSG(v.cap == 5, "expected capacity of %d, found %lu", VEC_INIT_CAP, v.cap);
    ASSERT_MSG(v.len == 0, "expected length of 0, found %lu", v.len);

    // Buffer contents should be unchanged
    for (size_t i = 0; i < v.cap; i++) {
        int val = *(int *)get_slot(&v, i);
        ASSERT_MSG(val == (int)i, "expected %d at index %lu, found %d", (int)i, i, val);
    }

    int out;
    ASSERT_MSG(vec_get(&v, 1, &out) == MID_ERR_EMPTY, "retrieved value even though length is 0");

    vec_destroy(&v);

    return 0;
}

int test_zero_capacity() {
    vector v1 = vec_new(NULL, 0, sizeof(int));
    assert(vec_cap(&v1) == 0);
    assert(vec_len(&v1) == 0);

    // A push should trigger a reallocation
    for (size_t i = 0; i < 3; i++) {
        assert(vec_push(&v1, &i) == 0);
    }
    assert(vec_cap(&v1) == VEC_INIT_CAP);
    assert(vec_len(&v1) == 3);

    vector v2 = vec_new(NULL, 0, sizeof(int));
    assert(vec_cap(&v2) == 0);
    assert(vec_len(&v2) == 0);

    // The vector that will extend v2
    vector v3 = vec_new((int[]){0, 1, 2, 3, 4}, 5, sizeof(int));
    assert(vec_cap(&v3) == 5);
    assert(vec_len(&v3) == 5);

    // An extend should trigger a reallocation
    assert(vec_extend(&v2, &v3) == 0);
    assert(vec_cap(&v2) == VEC_INIT_CAP);
    assert(vec_len(&v2) == 5);

    vector v4 = vec_new(NULL, 0, sizeof(int));
    assert(vec_cap(&v4) == 0);
    assert(vec_len(&v4) == 0);

    // The array that will extend v4
    int vals[] = {0, 1, 2, 3};
    size_t vals_len = 4;

    // An extend w/ array should trigger a reallocation
    assert(vec_extend_with_array(&v4, &vals, vals_len) == 0);
    assert(vec_cap(&v4) == VEC_INIT_CAP);
    assert(vec_len(&v4) == 4);

    vec_destroy(&v1);
    vec_destroy(&v2);
    vec_destroy(&v3);
    vec_destroy(&v4);

    return 0;
}

int test_empty() {
    vector v = vec_new(NULL, 0, sizeof(int));

    int out;
    // get should return failure
    ASSERT_MSG(vec_get(&v, 0, &out) == MID_ERR_EMPTY, "expected failure for empty vector");
    // remove should return failure
    ASSERT_MSG(vec_remove(&v, 0, &out) == MID_ERR_EMPTY, "expected failure for empty vector");
    // pop should fail
    ASSERT_MSG(vec_pop(&v, &out) == MID_ERR_EMPTY, "expected failure for empty vector");
    // swap should fail
    ASSERT_MSG(vec_swap(&v, 0, 1) == MID_ERR_RANGE, "expected failure for empty vector");

    vec_destroy(&v);

    return 0;
}

int test_one_element() {
    int i0 = 23, i1 = 27;

    vector v = vec_new((int[]){i0}, 1, sizeof(int));

    ASSERT_MSG(vec_is_empty(&v) == false, "vector created was non-empty");

    int out;
    assert(vec_get(&v, 0, &out) == 0);
    ASSERT_MSG((out == i0), "expected %d, found %d", i0, out);
    ASSERT_MSG(vec_len(&v) == 1, "expected vector length to remain unchanged");

    assert(vec_pop(&v, &out) == 0);
    ASSERT_MSG(out == i0, "expected %d, found %d", i0, out);
    ASSERT_MSG(vec_len(&v) == 0, "expected length to decrease");
    assert(vec_is_empty(&v) == true);

    assert(vec_push(&v, &i1) == 0);
    ASSERT_MSG(vec_len(&v) == 1, "expected vector length to increase");
    assert(vec_is_empty(&v) == false);

    assert(vec_remove(&v, 0, &out) == 0);
    ASSERT_MSG(out == i1, "excpected %d, found %d", i1, out);
    ASSERT_MSG(vec_len(&v) == 0, "expected vector length to decrease");
    assert(vec_is_empty(&v) == true);

    assert(vec_reverse(&v) == 0);

    vec_destroy(&v);

    return 0;
}

int test_max_capacity() {
    vector v = vec_new(NULL, 0, sizeof(int));

    for (size_t i = 0; i < 15; i++) {
        assert(vec_push(&v, &i) == 0);
    }
    assert(vec_len(&v) == 15);
    assert(vec_is_empty(&v) == false);  

    for (size_t i = 0; i < v.len; i++) {
        int out;
        assert(vec_get(&v, i, &out) == 0);
        ASSERT_MSG(out == (int)i, "expected %lu at index %lu, found %d", i, i, out);
        assert(vec_len(&v) == 15); 
    }

    assert(vec_reverse(&v) == 0);
    for (size_t i = 0; i < v.len; i++) {
        int out;
        assert(vec_get(&v, i, &out) == 0);
        ASSERT_MSG(out == (int)(14 - i), "expected %lu at index %lu, found %d", 14 - i, i, out);
        assert(vec_len(&v) == 15);
        assert(vec_is_empty(&v) == false);
    }

    assert(vec_reverse(&v) == 0);
    for (size_t i = 0; i < v.len; i++) {
        int out;
        assert(vec_get(&v, i, &out) == 0);
        ASSERT_MSG(out == (int)i, "expected %lu at index %lu, found %d", i, i, out);
        assert(vec_len(&v) == 15);
        assert(vec_is_empty(&v) == false);
    }

    size_t len = v.len;
    for (size_t i = 0; i < len; i++) {
        int out;
        assert(vec_pop(&v, &out) == 0);
        ASSERT_MSG(out == (int)(14 - i), "expected %lu at index %lu, found %d", 14 - i, i, out);
        assert(vec_len(&v) == 14 - i);
        if (i < 14) {
            assert(vec_is_empty(&v) == false);
        } else {
            assert(vec_is_empty(&v) == true);
        }
        
    }

    len = 128;
    for (size_t i = 0; i < v.cap; i++) {
        assert(vec_push(&v, &i) == 0);
    }
    assert(vec_len(&v) == len);
    assert(vec_is_empty(&v) == false); 

    len = v.len;
    for (size_t i = 0; i < len; i++) {
        int out;
        assert(vec_remove(&v, 0, &out) == 0);
        ASSERT_MSG(out == (int)i, "expected %lu at index %lu, found %d", i, i, out);
        assert(vec_len(&v) == (len - 1) - i);
        if (i < len - 1) {
            assert(vec_is_empty(&v) == false);
        } else {
            assert(vec_is_empty(&v) == true);
        }
        
    }

    for (size_t i = 0; i < v.cap; i++) {
        assert(vec_push(&v, &i) == 0);
    }
    assert(vec_len(&v) == len);
    assert(vec_is_empty(&v) == false);

    int out;
    assert(vec_swap(&v, 0, 4) == 0);
    assert(vec_get(&v, 0, &out) == 0);
    ASSERT_MSG(out == 4, "expected 0, found %d", out);
    assert(vec_get(&v, 4, &out) == 0);
    ASSERT_MSG(out == 0, "expected 4, found %d", out);

    vec_destroy(&v);

    return 0;
}

int test_vec_ptr() {
    int vals[] = {0, 1, 2, 3, 4};
    int *val_ptrs[] = {&vals[0], &vals[1], &vals[2], &vals[3], &vals[4]};
    
    vector v = vec_new(val_ptrs, 5, sizeof(int *));

    for (size_t i = 0; i < v.len; i++) {
        int *out = NULL;
        assert(vec_get(&v, i, &out) == 0);
        ASSERT_MSG(out == val_ptrs[i], "expected %p at index %lu, found %p", val_ptrs[i], i, out);
        assert(vec_len(&v) == 5);
    }

    assert(vec_reverse(&v) == 0);
    for (size_t i = 0; i < v.len; i++) {
        int *out = NULL;
        assert(vec_get(&v, i, &out) == 0);
        ASSERT_MSG(out == val_ptrs[4 - i], "expected %p at index %lu, found %p", val_ptrs[4 - i], i, out);
        assert(vec_len(&v) == 5);
        assert(vec_is_empty(&v) == false);
    }

    assert(vec_reverse(&v) == 0);
    for (size_t i = 0; i < v.len; i++) {
        int *out = NULL;
        assert(vec_get(&v, i, &out) == 0);
        ASSERT_MSG(out == val_ptrs[i], "expected %p at index %lu, found %p", val_ptrs[i], i, out);
        assert(vec_len(&v) == 5);
        assert(vec_is_empty(&v) == false);
    }

    size_t len = v.len;
    for (size_t i = 0; i < len; i++) {
        int *out = NULL;
        assert(vec_pop(&v, &out) == 0);
        ASSERT_MSG(out == val_ptrs[4 - i],  "expected %p at index %lu, found %p", val_ptrs[4 - i], i, out);
        assert(vec_len(&v) == 4 - i);
        if (i < 4) {
            assert(vec_is_empty(&v) == false);
        } else {
            assert(vec_is_empty(&v) == true);
        }
    }

    for (size_t i = 0; i < v.cap; i++) {
        assert(vec_push(&v, &val_ptrs[i]) == 0);
    }
    assert(vec_len(&v) == 5);
    assert(vec_is_empty(&v) == false); 

    len = v.len;
    for (size_t i = 0; i < len; i++) {
        int *out = NULL;
        assert(vec_remove(&v, 0, &out) == 0);
        ASSERT_MSG(out == val_ptrs[i], "expected %p at index %lu, found %p", val_ptrs[i], i, out);
        assert(vec_len(&v) == 4 - i);
        if (i < 4) {
            assert(vec_is_empty(&v) == false);
        } else {
            assert(vec_is_empty(&v) == true);
        }
    }

    for (size_t i = 0; i < v.cap; i++) {
        assert(vec_push(&v, &val_ptrs[i]) == 0);
    }
    assert(vec_len(&v) == 5);
    assert(vec_is_empty(&v) == false);

    int *out = NULL;
    assert(vec_swap(&v, 0, 4) == 0);
    assert(vec_get(&v, 0, &out) == 0);
    ASSERT_MSG(out == val_ptrs[4], "expected %p, found %p", val_ptrs[4], out);
    assert(vec_get(&v, 4, &out) == 0);
    ASSERT_MSG(out == val_ptrs[0], "expected %p, found %p", val_ptrs[0], out);

    vec_destroy(&v);

    return 0;
}

int test_vec_char() {
    vector v = vec_new("Hello, World!\n", 14, sizeof(char));

    char *vals = "Hello, World!\n";
    for (size_t i = 0; i < v.len; i++) {
        char out;
        assert(vec_get(&v, i, &out) == 0);
        ASSERT_MSG(out == vals[i], "expected '%c' at index %lu, found '%c'", vals[i], i, out);
        assert(vec_len(&v) == 14);
    }

    assert(vec_reverse(&v) == 0);
    for (size_t i = 0; i < v.len; i++) {
        char out;
        assert(vec_get(&v, i, &out) == 0);
        ASSERT_MSG(out == vals[13 - i], "expected '%c' at index %lu, found '%c'", vals[4 - i], i, out);
        assert(vec_len(&v) == 14);
        assert(vec_is_empty(&v) == false);
    }

    assert(vec_reverse(&v) == 0);
    for (size_t i = 0; i < v.len; i++) {
        char out;
        assert(vec_get(&v, i, &out) == 0);
        ASSERT_MSG(out == vals[i], "expected '%c' at index %lu, found '%c'", vals[i], i, out);
        assert(vec_len(&v) == 14);
        assert(vec_is_empty(&v) == false);
    }

    size_t len = v.len;
    for (size_t i = 0; i < len; i++) {
        char out;
        assert(vec_pop(&v, &out) == 0);
        ASSERT_MSG(out == vals[13 - i],  "expected '%c' at index %lu, found '%c'", vals[4 - i], i, out);
        assert(vec_len(&v) == 13 - i);
        if (i < 13) {
            assert(vec_is_empty(&v) == false);
        } else {
            assert(vec_is_empty(&v) == true);
        }
    }

    for (size_t i = 0; i < v.cap; i++) {
        assert(vec_push(&v, &vals[i]) == 0);
    }
    assert(vec_len(&v) == 14);
    assert(vec_is_empty(&v) == false); 

    len = v.len;
    for (size_t i = 0; i < len; i++) {
        char out;
        assert(vec_remove(&v, 0, &out) == 0);
        ASSERT_MSG(out == vals[i], "expected '%c' at index %lu, found '%c'", vals[i], i, out);
        assert(vec_len(&v) == 13 - i);
        if (i < 13) {
            assert(vec_is_empty(&v) == false);
        } else {
            assert(vec_is_empty(&v) == true);
        }
    }

    for (size_t i = 0; i < v.cap; i++) {
        assert(vec_push(&v, &vals[i]) == 0);
    }
    assert(vec_len(&v) == 14);
    assert(vec_is_empty(&v) == false);

    char out;
    assert(vec_swap(&v, 0, 4) == 0);
    assert(vec_get(&v, 0, &out) == 0);
    ASSERT_MSG(out == vals[4], "expected '%c', found '%c'", vals[4], out);
    assert(vec_get(&v, 4, &out) == 0);
    ASSERT_MSG(out == vals[0], "expected '%c', found '%c'", vals[0], out);

    vec_destroy(&v);

    return 0;
}

int main()
{
    TEST_STATUS(test_vec_new());
    TEST_STATUS(test_vec_push());
    TEST_STATUS(test_vec_pop());
    TEST_STATUS(test_vec_realloc());
    TEST_STATUS(test_vec_extend());
    TEST_STATUS(test_vec_extend_with_array());
    TEST_STATUS(test_vec_insert());
    TEST_STATUS(test_vec_insert_ext());
    TEST_STATUS(test_vec_remove());
    TEST_STATUS(test_vec_get());
    TEST_STATUS(test_vec_reverse());
    TEST_STATUS(test_vec_swap());
    TEST_STATUS(test_vec_clear());

    TEST_STATUS(test_zero_capacity());
    TEST_STATUS(test_empty());
    TEST_STATUS(test_one_element());
    TEST_STATUS(test_max_capacity());

    TEST_STATUS(test_vec_ptr());
    TEST_STATUS(test_vec_char());

    return 0;
}