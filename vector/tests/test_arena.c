#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdalign.h>
#include "arena.h"
#include "test.h"


/*

Stress

Run a few thousand allocations with random sizes (1 to 256) and random power-of-two alignments. Fill each with a unique byte and keep a shadow list. At the end, verify every region's contents and alignment, and check for overlaps. Reset and repeat.

*/


int test_arena_two_allocs() {
    Arena a = arena_new(128 * sizeof(int));
    
    int *p1 = arena_alloc(&a, sizeof(int));
    ASSERT_MSG(p1 != NULL, "arena_alloc returned NULL pointer");
    *p1 = 33;
    int *p2 = arena_alloc(&a, sizeof(int));
    ASSERT_MSG(p2 != NULL, "arena_alloc returned NULL pointer");
    *p2 = 89;
    assert(p1 != p2);
    ASSERT_MSG(*p1 == 33, "expected 33, found %d", *p1);
    ASSERT_MSG(*p2 == 89, "expected 89, found %d", *p2);
    ASSERT_MSG(p1 + sizeof(int) <= p2, "expected pointers to not overlap");

    arena_destroy(&a);

    return 0;
}

int test_arena_alignment_one_byte() {
    size_t size = 4096;
    size_t count = size / 16;
    Arena a = arena_new(size * sizeof(char));

    char *ptrs[256] = {0};
    for (size_t i = 0; i < size; i++) {
        char *p = arena_alloc(&a, sizeof(char));
        if (i == count) {
            ASSERT_MSG(p == NULL, "arena_alloc returned non-NULL pointer at max capacity");
            break;
        }
        *p = 'a';
        ptrs[i] = p;
        ASSERT_MSG(((uintptr_t)(p) & (alignof(char) - 1)) == 0, "expected 16-bit alignment");
    }

    // check each value has 'a'
    for (size_t i = 0; i < count; i++) {
        assert(ptrs[i] != NULL);
        ASSERT_MSG(*ptrs[i] == 'a', "expected 'a', found %c", *ptrs[i]);
    }

    arena_destroy(&a);

    return 0;
}

int test_arena_alignment_ubsan() {
    typedef struct {
        char str[3];
        double d;
    } test_struct;

    size_t size = 256;
    Arena a = arena_new(size * sizeof(char));

    test_struct *test = arena_alloc(&a, sizeof(test_struct *));
    test->d = 3.14;
    test->str[0] = 'a';
    test->str[1] = 'b';
    test->str[2] = '\0';

    arena_destroy(&a);

    return 0;
}

int test_arena_alloc_max_cap() {
    size_t size = 256;
    Arena a = arena_new(size * sizeof(char));

    char *str = arena_alloc(&a, size * sizeof(char));
    ASSERT_MSG(str != NULL, "allocating max capacity failed");

    int *i = arena_alloc(&a, sizeof(int *));
    ASSERT_MSG(i == NULL, "allocated past max capacity"); 

    arena_destroy(&a);

    return 0;
}

int test_arena_failed_alloc_does_not_change_offset() {
    size_t size = 256;
    Arena a = arena_new(size * sizeof(char));

    char *str = arena_alloc(&a, (size - 32) * sizeof(char));
    ASSERT_MSG(str != NULL, "allocating %zu capacity failed", (size - 32) * sizeof(char));

    // allocate more than what's left
    char *i = arena_alloc(&a, 48 * sizeof(char));
    ASSERT_MSG(i == NULL, "allocated past max capacity"); 

    // allocate available amount
    char *j = arena_alloc(&a, 32 * sizeof(char));
    ASSERT_MSG(j != NULL, "failed to allocate available space"); 

    arena_destroy(&a);

    return 0;
}

int test_arena_alloc_zero() {
    Arena a = arena_new(0);

    char *str = arena_alloc(&a, sizeof(char));
    ASSERT_MSG(str == NULL, "allocated with 0 sized arena");

    arena_destroy(&a);

    return 0;
}

int test_arena_alloc_overflow_offset() {
    Arena a = arena_new(256);

    arena_alloc(&a, 1);

    void *tmp0 = arena_alloc(&a, SIZE_MAX);
    ASSERT_MSG(tmp0 == NULL, "memory allocated by overflowing offset");

    // can still use arena after failure
    void *q = arena_alloc(&a, 16);
    assert(q != NULL);
    memset(q, 0xAB, 16);

    void *tmp1 = arena_alloc(&a, (SIZE_MAX / 2) + 1);
    ASSERT_MSG(tmp1 == NULL, "memory allocated by overflowing offset");

    // can still use arena after failure
    void *r = arena_alloc(&a, 16);
    assert(r != NULL);
    memset(r, 0xAB, 16);

    void *tmp2 = arena_alloc(&a, SIZE_MAX - 16);
    ASSERT_MSG(tmp2 == NULL, "memory allocated by overflowing offset");

    // can still use arena after failure
    void *s = arena_alloc(&a, 16);
    assert(s != NULL);
    memset(s, 0xAB, 16);

    arena_destroy(&a);

    return 0;
}

int test_arena_alloc_reset_alloc() {
    Arena a = arena_new(256);

    void *p0 = arena_alloc(&a, 1);
    
    arena_free(&a);

    void *p1 = arena_alloc(&a, 1);
    ASSERT_MSG(p0 == p1, "expected %p, found %p", p0, p1);

    arena_destroy(&a);

    return 0;
}

int test_arena_reset_on_empty() {
    Arena a = arena_new(256);

    arena_free(&a);

    // reset again should not fail
    arena_free(&a);

    arena_destroy(&a);

    return 0;
}

int test_arena_fill_reset_fill() {
    size_t size = 256;
    Arena a = arena_new(size);

    // fill arena
    for (size_t i = 0; i < (size / SYSTEM_ALIGNMENT); i++) {
        char *s = arena_alloc(&a, sizeof(char));
        assert(s != NULL);
        *s = 'a';
    }

    // reset arena
    arena_free(&a);

    // fill again
    char *ptrs[16] = {0};
    for (size_t i = 0; i < (size / SYSTEM_ALIGNMENT); i++) {
        char *s = arena_alloc(&a, sizeof(char));
        assert(s != NULL);
        *s = 'c';
        ptrs[i] = s;
    }

    for (size_t i = 0; i < (size / SYSTEM_ALIGNMENT); i++) {
        ASSERT_MSG(*ptrs[i] == 'c', "expected 'c', found %c", *ptrs[i]);
    }

    arena_destroy(&a);

    return 0;
}

int test_arena_destroy_twice() {
    size_t size = 256;
    Arena a = arena_new(size);

    arena_destroy(&a);

    arena_destroy(&a);

    return 0;
}

int test_arena_destroy_null() {
    arena_destroy(NULL);

    return 0;
}

int test_arena_stress() {
    size_t size = 256;
    Arena a = arena_new(size);

    arena_destroy(&a);

    return 0;
}

int test_arena_create_destroy_cycles(void) {
    const int cycles = 2000;
    for (int i = 0; i < cycles; i++) {
        Arena a = arena_new(4096);
        void *p = arena_alloc(&a, 128);
        ASSERT_MSG(p != NULL, "cycle %d: allocation in a fresh arena failed", i);
        if (p) memset(p, 0xAA, 128);
        arena_destroy(&a);
    }

    return 0;
}

int main(void) {
    TEST_STATUS(test_arena_two_allocs());
    TEST_STATUS(test_arena_alignment_one_byte());
    TEST_STATUS(test_arena_alignment_ubsan());
    TEST_STATUS(test_arena_alloc_max_cap());
    TEST_STATUS(test_arena_failed_alloc_does_not_change_offset());
    TEST_STATUS(test_arena_alloc_zero());
    TEST_STATUS(test_arena_alloc_overflow_offset());
    TEST_STATUS(test_arena_alloc_reset_alloc());
    TEST_STATUS(test_arena_reset_on_empty());
    TEST_STATUS(test_arena_fill_reset_fill());
    TEST_STATUS(test_arena_destroy_twice());
    TEST_STATUS(test_arena_destroy_null());
    TEST_STATUS(test_arena_create_destroy_cycles());

    return 0;
}