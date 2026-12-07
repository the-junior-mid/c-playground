#include <assert.h>
#include <stdio.h>
#include <stdalign.h>
#include "arena.h"
#include "test.h"


/*

Alignment

Allocate 1 byte, then 8 bytes: the second pointer should be aligned to whatever you promise (8 or 16).
Explicit alignment (if you support it): for each power of two from 1 to 4096, do a 1-byte alloc to knock the offset off, then check the next pointer is aligned.
Allocate a struct with a double or long double after an odd-sized allocation, and write to it under UBSan.

Capacity limits

Request exactly the remaining capacity: should succeed. One byte more: should return NULL.
Allocate 1 byte repeatedly until NULL. The count should equal the capacity you asked for, minus any header. This catches "wastes the last byte" off-by-ones.
After a failed allocation, a small allocation that still fits should succeed. A failure must not advance the offset.

Overflow

alloc(SIZE_MAX), alloc(SIZE_MAX - 1), alloc(SIZE_MAX / 2 + 1) all return NULL.
A size that only wraps once alignment padding is added, such as SIZE_MAX - 7 with 8-byte alignment. Do this after a 1-byte alloc so the offset is non-zero.
alloc(0): don't crash, and don't consume the arena.

Reset

Allocate, reset, allocate again: you should get the same first pointer and the full capacity back.
Reset on an empty arena, and reset twice in a row, shouldn't crash.
Fill the arena, reset, fill it again with a different pattern, and verify the contents.

Lifecycle

create(0) and create(1): either returns NULL or gives a usable (possibly empty) arena.
Two arenas are independent: resetting or destroying one doesn't touch the other's data.
destroy(NULL), if you promise it's safe like free(NULL).

Stress

Run a few thousand allocations with random sizes (1 to 256) and random power-of-two alignments. Fill each with a unique byte and keep a shadow list. At the end, verify every region's contents and alignment, and check for overlaps. Reset and repeat.

If you have these features

Mark/restore (scratch arenas): restoring a mark rewinds exactly, and nested marks restore in LIFO order.
Growth by chaining blocks: old pointers stay valid after growth, and a single request larger than the block size is handled.
Zeroing allocation: every byte is zero, including padding, even after a reset over dirty memory.
Caller-supplied backing buffer: pass buf + 1 to check you align the actual pointer, not just the offset.

Tooling

Run everything with -fsanitize=address,undefined. A memset over every returned region catches over-reported capacity.
Also try valgrind and -O0 vs -O2.
Optional: a libFuzzer harness that interprets input bytes as a random sequence of alloc/reset calls.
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

int test_arena_alignment() {
    Arena a = arena_new(128 * sizeof(int));
    
    char *p1 = arena_alloc(&a, sizeof(char));
    ASSERT_MSG(p1 != NULL, "arena_alloc returned NULL pointer");
    ASSERT_MSG(((uintptr_t)(p1) & (alignof(char) - 1)) == 0, "expected 16-bit alignment");
    *p1 = 'a';
    int *p2 = arena_alloc(&a, sizeof(size_t));
    ASSERT_MSG(p2 != NULL, "arena_alloc returned NULL pointer");
    ASSERT_MSG(((uintptr_t)(p2) & (alignof(int) - 1)) == 0, "expected 16-bit alignment");
    *p2 = 123561166;

    arena_destroy(&a);

    return 0;
}


int main(void) {
    TEST_STATUS(test_arena_two_allocs());
    TEST_STATUS(test_arena_alignment());

    return 0;
}