#include "geomaris/geomaris_quat_inverse_q.h"

#include <limits.h>
#include <stddef.h>

typedef struct uint128_pair { uint64_t hi, lo; } uint128_pair;

static uint64_t abs_i32(int32_t value)
{
    return value < 0 ? (uint64_t)(-(int64_t)value) : (uint64_t)value;
}

static uint128_pair add_u64(uint128_pair a, uint64_t b)
{
    uint64_t old = a.lo;
    a.lo += b;
    if (a.lo < old) ++a.hi;
    return a;
}

static uint128_pair multiply_u128_u32(uint128_pair a, uint32_t b)
{
    uint64_t low_lo = (a.lo & UINT64_C(0xffffffff)) * b;
    uint64_t low_hi = (a.lo >> 32) * b;
    uint128_pair result;
    uint64_t shifted = low_hi << 32;
    result.lo = low_lo + shifted;
    result.hi = a.hi * b + (low_hi >> 32) + (result.lo < low_lo ? 1u : 0u);
    return result;
}

static int compare_u128(uint128_pair a, uint128_pair b)
{
    if (a.hi != b.hi) return a.hi < b.hi ? -1 : 1;
    if (a.lo != b.lo) return a.lo < b.lo ? -1 : 1;
    return 0;
}

static uint128_pair subtract_u128(uint128_pair a, uint128_pair b)
{
    uint128_pair result;
    result.lo = a.lo - b.lo;
    result.hi = a.hi - b.hi - (a.lo < b.lo ? 1u : 0u);
    return result;
}

static uint128_pair shift_left_one(uint128_pair value)
{
    uint128_pair result;
    result.hi = (value.hi << 1) | (value.lo >> 63);
    result.lo = value.lo << 1;
    return result;
}

static uint32_t divide_round_even(uint128_pair numerator, uint128_pair denominator,
                                 uint32_t limit, bool *overflow)
{
    uint32_t lo = 0u;
    uint32_t hi = limit;
    uint128_pair product;
    uint128_pair remainder;
    uint128_pair twice_remainder;
    int comparison;
    product = multiply_u128_u32(denominator, limit);
    if (compare_u128(numerator, product) > 0) {
        *overflow = true;
        return 0u;
    }
    while (lo < hi) {
        uint32_t mid = lo + (hi - lo) / 2u + (hi - lo) % 2u;
        product = multiply_u128_u32(denominator, mid);
        if (compare_u128(product, numerator) <= 0) lo = mid;
        else hi = mid - 1u;
    }
    product = multiply_u128_u32(denominator, lo);
    remainder = subtract_u128(numerator, product);
    twice_remainder = shift_left_one(remainder);
    comparison = compare_u128(twice_remainder, denominator);
    if (comparison > 0 || (comparison == 0 && (lo & 1u) != 0u)) {
        if (lo == limit) {
            *overflow = true;
            return 0u;
        }
        ++lo;
    }
    return lo;
}

bool geomaris_quat_inverse_q(const int32_t input_q1_30[4], int32_t output_q1_30[4])
{
    uint128_pair norm_squared = { 0u, 0u };
    uint128_pair numerators[4];
    int32_t result[4];
    unsigned i;
    if (input_q1_30 == NULL || output_q1_30 == NULL) return false;
    for (i = 0u; i < 4u; ++i) {
        uint64_t magnitude = abs_i32(input_q1_30[i]);
        norm_squared = add_u64(norm_squared, magnitude * magnitude);
    }
    if (norm_squared.hi == 0u && norm_squared.lo == 0u) return false;
    for (i = 0u; i < 4u; ++i) {
        unsigned source = i == 0u ? 0u : i;
        uint64_t magnitude = abs_i32(input_q1_30[source]);
        numerators[i].hi = magnitude >> 4;
        numerators[i].lo = magnitude << 60;
    }
    for (i = 0u; i < 4u; ++i) {
        bool negative = i == 0u ? input_q1_30[0] < 0 : input_q1_30[i] > 0;
        uint32_t limit = negative ? UINT32_C(2147483648) : UINT32_C(2147483647);
        bool overflow = false;
        uint32_t magnitude = divide_round_even(numerators[i], norm_squared, limit, &overflow);
        if (overflow) return false;
        result[i] = negative ? (magnitude == UINT32_C(2147483648) ? INT32_MIN :
                                -(int32_t)magnitude) : (int32_t)magnitude;
    }
    for (i = 0u; i < 4u; ++i) output_q1_30[i] = result[i];
    return true;
}
