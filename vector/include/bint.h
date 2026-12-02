#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "vector.h"

#ifndef MID_BINT_H
#define MID_BINT_H


#define BINT_BASE ((__uint128_t)1 << 64)

/// @brief Store the arbitrarily large integer in an array. Each element is a uint64_t.
typedef struct {
    uint64_t *items;
    size_t capacity;
    size_t len;
} bint;

/// @brief Create a big integer from the provided @p a. Note the order of the number is reversed, so the least significant digit is first.
/// @param[in] a An array of `uint64_t` to copy into a `bint` struct.
/// @param[in] len The length of @p a.
/// @return `bint` struct. Aborts if malloc fails.
bint bint_new(const uint64_t *a, size_t len);

/// @brief Print the `bint` in decimal notation.
/// @param[in] a The `bint` to print.
void bint_print(const bint *a);

/// @brief Copy the contents of @p b into @p a.
/// @param[in, out] a The result `bint`. Must be initialized.
/// @param[in]      b The `bint` to copy into @p a. Must be initialized.
void bint_copy(bint *a, bint b);

/// @brief Add @p b to @p a, and store the result in @p a.
/// @param[in, out] a The result `bint`. Must be initialized.
/// @param[in]      b The `bint` to add to @p a. Must be initialized.
/// @return 
int bint_add(bint *a, bint b);

/// @brief Subtract @p b from @p a, and store the result in @p a.
/// @param[in, out] a The result `bint`. Must be initialized.
/// @param[in]      b The `bint` to subtract to @p a. Must be initialized.
/// @return 
int bint_sub(bint *a, bint b);

/// @brief Multiply @p a by @p b, and store the result in @p a.
/// @param[in, out] a The result `bint`. Must be initialized.
/// @param[in]      b The `bint` to multiply @p a with. Must be initialized.
/// @return 
int bint_mult(bint *a, bint b);

/// @brief Divide @p a by @p b, and store the result in @p a.
/// @param[in, out] a The result `bint`. Must be initialized.
/// @param[in]      b The `bint` to divide @p a by. Must be initialized.
/// @return 
int bint_div(bint *a, bint b);

/// @brief Test if @p a == @p b.
/// @param[in] a An initialized `bint`.
/// @param[in] b An initialized `bint`.
/// @return 
bool bint_eq(const bint *a, bint b);

void bint_free(bint a);

#endif