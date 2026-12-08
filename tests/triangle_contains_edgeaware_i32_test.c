#include <geomaris/geomaris_triangle_contains_edgeaware_i32.h>

#include <stdint.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

/* Independent reference for the bounded randomized domain below. Differences
 * are at most 2,000,000, so each exact cross product fits in int64_t. */
static int64_t cross(int32_t ax, int32_t ay, int32_t bx, int32_t by,
                     int32_t px, int32_t py)
{
    return ((int64_t)bx - ax) * ((int64_t)py - ay) -
           ((int64_t)by - ay) * ((int64_t)px - ax);
}

static int reference_contains(int32_t ax, int32_t ay,
                              int32_t bx, int32_t by,
                              int32_t cx, int32_t cy,
                              int32_t px, int32_t py)
{
    int64_t area = cross(ax, ay, bx, by, cx, cy);
    int64_t ab, bc, ca;
    if (area == 0) return -1;
    ab = cross(ax, ay, bx, by, px, py);
    bc = cross(bx, by, cx, cy, px, py);
    ca = cross(cx, cy, ax, ay, px, py);
    return area > 0 ? (ab >= 0 && bc >= 0 && ca >= 0)
                    : (ab <= 0 && bc <= 0 && ca <= 0);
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

static int32_t bounded_coordinate(uint32_t *state)
{
    return (int32_t)(next_u32(state) % 2000001u) - 1000000;
}

int main(void)
{
    bool result = true;
    uint32_t seed = UINT32_C(0x71c8a93d);
    unsigned i;

    CHECK(geomaris_triangle_contains_edgeaware_i32(
        0, 0, 10, 0, 0, 10, 1, 1, &result) && result);
    CHECK(geomaris_triangle_contains_edgeaware_i32(
        0, 0, 10, 0, 0, 10, 5, 0, &result) && result);
    CHECK(geomaris_triangle_contains_edgeaware_i32(
        0, 0, 10, 0, 0, 10, 9, 9, &result) && !result);

    /* Reversing winding must not change the closed-triangle result. */
    CHECK(geomaris_triangle_contains_edgeaware_i32(
        0, 0, 10, 0, 0, 10, 3, 3, &result) && result);
    CHECK(geomaris_triangle_contains_edgeaware_i32(
        0, 0, 0, 10, 10, 0, 3, 3, &result) && result);

    /* The full-width right triangle has exact, easily verified cases. */
    CHECK(geomaris_triangle_contains_edgeaware_i32(
        INT32_MIN, INT32_MIN, INT32_MAX, INT32_MIN,
        INT32_MIN, INT32_MAX, INT32_MIN, INT32_MIN, &result) && result);
    CHECK(geomaris_triangle_contains_edgeaware_i32(
        INT32_MIN, INT32_MIN, INT32_MAX, INT32_MIN,
        INT32_MIN, INT32_MAX, 0, 0, &result) && !result);

    result = true;
    CHECK(!geomaris_triangle_contains_edgeaware_i32(
        0, 0, 1, 1, 2, 2, 1, 1, &result) && result);
    CHECK(!geomaris_triangle_contains_edgeaware_i32(
        0, 0, 1, 0, 0, 1, 0, 0, 0));

    for (i = 0; i < 100000u; ++i) {
        int32_t ax = bounded_coordinate(&seed);
        int32_t ay = bounded_coordinate(&seed);
        int32_t bx = bounded_coordinate(&seed);
        int32_t by = bounded_coordinate(&seed);
        int32_t cx = bounded_coordinate(&seed);
        int32_t cy = bounded_coordinate(&seed);
        int32_t px = bounded_coordinate(&seed);
        int32_t py = bounded_coordinate(&seed);
        int expected = reference_contains(ax, ay, bx, by, cx, cy, px, py);
        bool actual = (i & 1u) != 0;
        bool ok = geomaris_triangle_contains_edgeaware_i32(
            ax, ay, bx, by, cx, cy, px, py, &actual);
        if (expected < 0) {
            CHECK(!ok && actual == ((i & 1u) != 0));
        } else {
            CHECK(ok && actual == (expected != 0));
        }
    }
    return 0;
}
