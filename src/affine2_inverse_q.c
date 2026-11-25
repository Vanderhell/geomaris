#include "geomaris/geomaris_affine2_inverse_q.h"
#include "geomaris_internal/checked_sub_i64.h"
#include <limits.h>
#include <stddef.h>

typedef struct { uint64_t hi, lo; } u128_pair;

static uint64_t magnitude_i64(int64_t v)
{
    return v < 0 ? (uint64_t)(-(v + 1)) + 1u : (uint64_t)v;
}

static u128_pair shifted_numerator(uint64_t value, unsigned shift)
{
    u128_pair n = {0u, value};
    if (shift != 0u) {
        n.hi = n.lo >> (64u - shift);
        n.lo <<= shift;
    }
    return n;
}

static bool divide_u128_u64(u128_pair n, uint64_t d, uint64_t *quotient, uint64_t *remainder)
{
    uint64_t q = 0u, r = 0u;
    unsigned bit;
    for (bit = 128u; bit > 0u; --bit) {
        const unsigned index = bit - 1u;
        const uint64_t next = index >= 64u ? ((n.hi >> (index - 64u)) & 1u)
                                           : ((n.lo >> index) & 1u);
        r = r * 2u + next; /* determinant magnitude is strictly less than 2^63 */
        if (r >= d) {
            r -= d;
            if (index >= 32u) return false;
            q |= UINT64_C(1) << index;
        }
    }
    *quotient = q;
    *remainder = r;
    return true;
}

static bool inverse_coefficient(int64_t adj, int64_t determinant, unsigned f, int32_t *out)
{
    const uint64_t den = magnitude_i64(determinant);
    const uint64_t mag = magnitude_i64(adj);
    uint64_t q, rem;
    const u128_pair n = shifted_numerator(mag, 2u*f);
    bool negative = (adj < 0) != (determinant < 0);
    if (!divide_u128_u64(n, den, &q, &rem)) return false;
    if (rem > den-rem || (rem == den-rem && (q & 1u) != 0u)) ++q;
    if ((!negative && q > INT32_MAX) || (negative && q > (UINT64_C(1) << 31))) return false;
    if (negative && q == (UINT64_C(1) << 31)) *out = INT32_MIN;
    else *out = negative ? -(int32_t)q : (int32_t)q;
    return true;
}

bool geomaris_affine2_inverse_q(const geomaris_matrix2_q *input, unsigned fractional_bits,
                          geomaris_matrix2_q *inverse)
{
    geomaris_matrix2_q a, result;
    int64_t p0, p1, determinant;
    int64_t adj[4];
    unsigned i;
    if (input == NULL || inverse == NULL || fractional_bits > 31u) return false;
    a = *input;
    p0 = (int64_t)a.element[0] * a.element[3];
    p1 = (int64_t)a.element[1] * a.element[2];
    if (!geomaris_checked_sub_i64(p0, p1, &determinant) || determinant == 0) return false;
    adj[0] = a.element[3]; adj[1] = -(int64_t)a.element[1];
    adj[2] = -(int64_t)a.element[2]; adj[3] = a.element[0];
    for (i = 0u; i < 4u; ++i) {
        if (!inverse_coefficient(adj[i], determinant, fractional_bits, &result.element[i])) return false;
    }
    *inverse = result;
    return true;
}
