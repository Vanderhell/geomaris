#include <geomaris/geomaris_normalize_vector3.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static int check_one(int32_t x, int32_t y, int32_t z)
{
    int32_t out_x = 7, out_y = 8, out_z = 9;
    long double norm, expected_x, expected_y, expected_z, output_norm;

    if (x == 0 && y == 0 && z == 0) {
        if (geomaris_q_normalize_vector3(x, y, z,
                                                    &out_x, &out_y, &out_z) ||
            out_x != 7 || out_y != 8 || out_z != 9) return 1;
        return 0;
    }
    if (!geomaris_q_normalize_vector3(x, y, z,
                                                 &out_x, &out_y, &out_z)) return 2;

    norm = sqrtl((long double)x * (long double)x +
                 (long double)y * (long double)y +
                 (long double)z * (long double)z);
    expected_x = (long double)x * 32768.0L / norm;
    expected_y = (long double)y * 32768.0L / norm;
    expected_z = (long double)z * 32768.0L / norm;
    if (fabsl((long double)out_x - expected_x) > 0.501L ||
        fabsl((long double)out_y - expected_y) > 0.501L ||
        fabsl((long double)out_z - expected_z) > 0.501L) return 3;

    output_norm = sqrtl((long double)out_x * out_x +
                        (long double)out_y * out_y +
                        (long double)out_z * out_z) / 32768.0L;
    return fabsl(output_norm - 1.0L) > 0.0001L ? 4 : 0;
}

static uint32_t next_u32(uint32_t *state)
{
    uint32_t value = *state;
    value ^= value << 13;
    value ^= value >> 17;
    value ^= value << 5;
    *state = value;
    return value;
}

static int32_t signed_from_bits(uint32_t bits)
{
    return (int32_t)((int64_t)bits - INT64_C(2147483648));
}

int main(void)
{
    static const int32_t edges[] = {
        INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX
    };
    uint32_t state = UINT32_C(0x7362aa91);
    unsigned i, j, k;
    int32_t a = 17, b = 18, c = 19;
    int code;

#ifdef GEOMARIS_EMBEDDED_TEST
    for (i = 0u; i < 24u; ++i) {
        int32_t x;
        for (j = 0u; j < 24u; ++j) {
            for (k = 0u; k < 24u; ++k) {
                x = (int32_t)i - 12;
                code = check_one(x, (int32_t)j - 12, (int32_t)k - 12);
#else
    for (i = 0u; i < 256u; ++i) {
        int32_t x;
        for (j = 0u; j < 256u; ++j) {
            for (k = 0u; k < 256u; ++k) {
                x = (int32_t)i - 128;
                code = check_one(x, (int32_t)j - 128, (int32_t)k - 128);
#endif
                if (code != 0) {
                    fprintf(stderr, "small domain failure (%ld,%ld,%ld), code %d\n",
                            (long)x, (long)((int32_t)j - 128),
                            (long)((int32_t)k - 128), code);
                    return 1;
                }
            }
        }
    }

    for (i = 0u; i < 7u; ++i) {
        for (j = 0u; j < 7u; ++j) {
            for (k = 0u; k < 7u; ++k) {
                code = check_one(edges[i], edges[j], edges[k]);
                if (code != 0) {
                    fprintf(stderr, "edge failure (%ld,%ld,%ld), code %d\n",
                            (long)edges[i], (long)edges[j], (long)edges[k], code);
                    return 2;
                }
            }
        }
    }

    for (i = 0u; i < 100000u; ++i) {
        int32_t x = signed_from_bits(next_u32(&state));
        int32_t y = signed_from_bits(next_u32(&state));
        int32_t z = signed_from_bits(next_u32(&state));
        code = check_one(x, y, z);
        if (code != 0) {
            fprintf(stderr, "seeded failure (%ld,%ld,%ld), code %d\n",
                    (long)x, (long)y, (long)z, code);
            return 3;
        }
    }

    CHECK(!geomaris_q_normalize_vector3(1, 2, 3, NULL, &b, &c));
    CHECK(b == 18 && c == 19);
    CHECK(!geomaris_q_normalize_vector3(1, 2, 3, &a, NULL, &c));
    CHECK(a == 17 && c == 19);
    CHECK(!geomaris_q_normalize_vector3(1, 2, 3, &a, &b, NULL));
    CHECK(a == 17 && b == 18);
    CHECK(!geomaris_q_normalize_vector3(1, 2, 3, &a, &b, &b));
    CHECK(a == 17 && b == 18);

    puts("q_normalize_vector3: reduced exhaustive + 343 boundary + 100,000 seeded + failure preservation PASS");
    return 0;
}
