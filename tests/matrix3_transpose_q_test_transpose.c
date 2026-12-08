#include <geomaris/geomaris_matrix3_transpose_q.h>
#include <stdint.h>
#include <limits.h>
#include <stddef.h>

static int16_t to_i16(uint32_t value)
{
    int32_t signed_value = (int32_t)(value & UINT32_C(0xffff));
    if (signed_value >= 32768) signed_value -= 65536;
    return (int16_t)signed_value;
}

static uint32_t next(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *state = x;
    return x;
}

static int same(const geomaris_matrix3_q15 *a, const geomaris_matrix3_q15 *b)
{
    unsigned i;
    for (i = 0; i < 9u; ++i) if (a->element[i] != b->element[i]) return 0;
    return 1;
}

static void oracle_transpose(const geomaris_matrix3_q15 *a, geomaris_matrix3_q15 *b)
{
    unsigned i;
    for (i = 0; i < 9u; ++i) b->element[i] = a->element[(i % 3u) * 3u + i / 3u];
}

static int64_t determinant(const geomaris_matrix3_q15 *a)
{
    const int64_t x0=a->element[0], x1=a->element[1], x2=a->element[2];
    const int64_t x3=a->element[3], x4=a->element[4], x5=a->element[5];
    const int64_t x6=a->element[6], x7=a->element[7], x8=a->element[8];
    return x0*x4*x8 + x1*x5*x6 + x2*x3*x7 - x2*x4*x6 - x1*x3*x8 - x0*x5*x7;
}

int main(void)
{
    static const int16_t edge[] = {INT16_MIN, -32767, -1, 0, 1, 32766, INT16_MAX};
    geomaris_matrix3_q15 a, b, expected, twice, sentinel;
    unsigned i, slot, j;
    uint32_t state = UINT32_C(0x5317a);
    for (slot = 0; slot < 9u; ++slot) {
        for (i = 0; i < 65536u; ++i) {
            for (j = 0; j < 9u; ++j) a.element[j] = (int16_t)(j + 1u);
            a.element[slot] = to_i16(i);
            oracle_transpose(&a, &expected);
            if (!geomaris_matrix3_transpose_q(&a, &b) || !same(&b, &expected)) return 1;
            if (!geomaris_matrix3_transpose_q(&b, &twice) || !same(&twice, &a)) return 2;
        }
    }
    for (i = 0; i < sizeof edge / sizeof edge[0]; ++i) {
        for (j = 0; j < 9u; ++j) a.element[j] = edge[(i + j) % (sizeof edge / sizeof edge[0])];
        oracle_transpose(&a, &expected);
        if (!geomaris_matrix3_transpose_q(&a, &b) || !same(&b, &expected)) return 3;
        if (determinant(&a) != determinant(&b)) return 4;
    }
    for (i = 0; i < 100000u; ++i) {
        for (j = 0; j < 9u; ++j) a.element[j] = to_i16(next(&state));
        oracle_transpose(&a, &expected);
        if (!geomaris_matrix3_transpose_q(&a, &b) || !same(&b, &expected)) return 5;
        if (!geomaris_matrix3_transpose_q(&b, &twice) || !same(&twice, &a)) return 6;
        if (determinant(&a) != determinant(&b)) return 7;
        if (!geomaris_matrix3_transpose_q(&a, &a) || !same(&a, &expected)) return 8;
    }
    for (j = 0; j < 9u; ++j) sentinel.element[j] = (int16_t)(100 + j);
    if (geomaris_matrix3_transpose_q(NULL, &sentinel)) return 9;
    for (j = 0; j < 9u; ++j) if (sentinel.element[j] != (int16_t)(100 + j)) return 10;
    if (geomaris_matrix3_transpose_q(&a, NULL)) return 11;
    return 0;
}
