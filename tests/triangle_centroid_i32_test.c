#include <geomaris/geomaris_triangle_centroid_i32.h>

#include <stdint.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static int32_t reference_mean3(int32_t a, int32_t b, int32_t c)
{
    int64_t sum = (int64_t)a + (int64_t)b + (int64_t)c;
    int64_t q = sum / 3;
    int64_t r = sum % 3;
    if (r >= 2) ++q;
    else if (r <= -2) --q;
    return (int32_t)q;
}

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static int32_t random_i32(uint32_t *state)
{
    uint32_t bits = next_u32(state);
    int64_t signed_value = bits <= INT32_MAX
        ? (int64_t)bits : (int64_t)bits - INT64_C(4294967296);
    return (int32_t)signed_value;
}

int main(void)
{
    static const int32_t edge[] = {
        INT32_MIN, INT32_MIN + 1, -3, -2, -1, 0, 1, 2, 3,
        INT32_MAX - 1, INT32_MAX
    };
    int32_t x = 123, y = -456;
    uint32_t seed = UINT32_C(0x489c31e7);
    unsigned i, j, k;

    for (i = 0; i < sizeof edge / sizeof edge[0]; ++i) {
        for (j = 0; j < sizeof edge / sizeof edge[0]; ++j) {
            for (k = 0; k < sizeof edge / sizeof edge[0]; ++k) {
                CHECK(geomaris_triangle_centroid_i32(
                    edge[i], edge[j], edge[k], edge[(i + j) % 11],
                    edge[(j + k) % 11], edge[(k + i) % 11], &x, &y));
                CHECK(x == reference_mean3(edge[i], edge[k], edge[(j + k) % 11]));
                CHECK(y == reference_mean3(edge[j], edge[(i + j) % 11], edge[(k + i) % 11]));
            }
        }
    }

    x = 123; y = -456;
    CHECK(!geomaris_triangle_centroid_i32(1, 2, 3, 4, 5, 6, 0, &y));
    CHECK(x == 123 && y == -456);
    CHECK(!geomaris_triangle_centroid_i32(1, 2, 3, 4, 5, 6, &x, 0));
    CHECK(x == 123 && y == -456);
    CHECK(!geomaris_triangle_centroid_i32(1, 2, 3, 4, 5, 6, &x, &x));
    CHECK(x == 123 && y == -456);

    for (i = 0; i < 100000u; ++i) {
        int32_t ax = random_i32(&seed), ay = random_i32(&seed);
        int32_t bx = random_i32(&seed), by = random_i32(&seed);
        int32_t cx = random_i32(&seed), cy = random_i32(&seed);
        CHECK(geomaris_triangle_centroid_i32(ax, ay, bx, by, cx, cy, &x, &y));
        CHECK(x == reference_mean3(ax, bx, cx));
        CHECK(y == reference_mean3(ay, by, cy));
        CHECK(x >= (ax < bx ? (ax < cx ? ax : cx) : (bx < cx ? bx : cx)));
        CHECK(x <= (ax > bx ? (ax > cx ? ax : cx) : (bx > cx ? bx : cx)));
        CHECK(y >= (ay < by ? (ay < cy ? ay : cy) : (by < cy ? by : cy)));
        CHECK(y <= (ay > by ? (ay > cy ? ay : cy) : (by > cy ? by : cy)));
    }
    return 0;
}
