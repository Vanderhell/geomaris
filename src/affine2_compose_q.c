#include "geomaris/geomaris_affine2_compose_q.h"
#include "geomaris_internal/checked_add_i64.h"
#include <limits.h>
#include <stddef.h>

static int64_t rne_i64(int64_t v, unsigned f)
{
    const uint64_t mag = v < 0 ? (uint64_t)(-(v + 1)) + 1u : (uint64_t)v;
    const uint64_t den = UINT64_C(1) << f;
    uint64_t q = mag / den;
    const uint64_t r = mag % den;
    if (r > den-r || (r == den-r && (q & 1u))) ++q;
    if (v >= 0) return (int64_t)q;
    if (q == (UINT64_C(1) << 63)) return INT64_MIN;
    return -(int64_t)q;
}

static bool dot_q(int32_t a, int32_t b, int32_t c, int32_t d,
                  unsigned f, int64_t *out)
{
    const int64_t p0 = (int64_t)a*b, p1 = (int64_t)c*d;
    int64_t sum;
    if (!geomaris_checked_add_i64(p0, p1, &sum)) return false;
    *out = rne_i64(sum, f);
    return true;
}

bool geomaris_affine2_compose_q(const geomaris_matrix2_q *outer_matrix, const int32_t outer_translation[2],
                          const geomaris_matrix2_q *inner_matrix, const int32_t inner_translation[2],
                          unsigned fractional_bits, geomaris_matrix2_q *output_matrix,
                          int32_t output_translation[2])
{
    geomaris_matrix2_q a, b, result;
    int32_t ta[2], tb[2], tr[2];
    unsigned row, col;
    if (outer_matrix == NULL || outer_translation == NULL || inner_matrix == NULL ||
        inner_translation == NULL || output_matrix == NULL || output_translation == NULL ||
        (const void *)output_matrix == (const void *)output_translation || fractional_bits > 31u) return false;
    a = *outer_matrix; b = *inner_matrix;
    ta[0] = outer_translation[0]; ta[1] = outer_translation[1];
    tb[0] = inner_translation[0]; tb[1] = inner_translation[1];
    for (row = 0u; row < 2u; ++row) {
        for (col = 0u; col < 2u; ++col) {
            int64_t coefficient;
            if (!dot_q(a.element[2u*row], b.element[col], a.element[2u*row+1u],
                       b.element[2u+col], fractional_bits, &coefficient) ||
                coefficient < INT32_MIN || coefficient > INT32_MAX) return false;
            result.element[2u*row+col] = (int32_t)coefficient;
        }
        {
            int64_t translated;
            if (!dot_q(a.element[2u*row], tb[0], a.element[2u*row+1u], tb[1],
                       fractional_bits, &translated)) return false;
            if (!geomaris_checked_add_i64(translated, ta[row], &translated)) return false;
            if (translated < INT32_MIN || translated > INT32_MAX) return false;
            tr[row] = (int32_t)translated;
        }
    }
    *output_matrix = result;
    output_translation[0] = tr[0]; output_translation[1] = tr[1];
    return true;
}
