#include "geomaris/geomaris_point_i32.h"
#include "geomaris/geomaris_polygon_evenodd_contains_i32.h"
#include "geomaris/geomaris_polygon_winding_number_i32.h"

#include <stddef.h>
#include <stdint.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static int32_t bounded(uint32_t *state)
{
    return (int32_t)(next_u32(state) % 2000001u) - 1000000;
}

static int rectangle_strictly_contains(int32_t x, int32_t y,
                                       int32_t left, int32_t bottom,
                                       int32_t right, int32_t top)
{
    return x > left && x < right && y > bottom && y < top;
}

static int64_t cross_i64(const geomaris_point_i32 *a,
                         const geomaris_point_i32 *b,
                         int32_t x, int32_t y)
{
    return ((int64_t)b->x - a->x) * ((int64_t)y - a->y) -
           ((int64_t)b->y - a->y) * ((int64_t)x - a->x);
}

static int reference_polygon(const geomaris_point_i32 *vertices, size_t count,
                             int32_t x, int32_t y, int32_t *winding,
                             int *parity)
{
    size_t i;
    int32_t w = 0;
    int odd = 0;
    for (i = 0u; i < count; ++i) {
        size_t next = (i + 1u == count) ? 0u : i + 1u;
        const geomaris_point_i32 *a = &vertices[i];
        const geomaris_point_i32 *b = &vertices[next];
        int64_t cross = cross_i64(a, b, x, y);
        if (cross == 0 && x >= (a->x < b->x ? a->x : b->x) &&
            x <= (a->x > b->x ? a->x : b->x) &&
            y >= (a->y < b->y ? a->y : b->y) &&
            y <= (a->y > b->y ? a->y : b->y)) return 0;
        if (a->y <= y && b->y > y && cross > 0) {
            ++w; odd = !odd;
        } else if (a->y > y && b->y <= y && cross < 0) {
            --w; odd = !odd;
        }
    }
    *winding = w;
    *parity = odd;
    return 1;
}

int main(void)
{
    geomaris_point_i32 rect[4];
    geomaris_point_i32 reversed[4];
    uint32_t seed = UINT32_C(0xa734d291);
    int32_t winding = 91;
    bool inside = true;
    unsigned i;

    rect[0].x = 0; rect[0].y = 0;
    rect[1].x = 10; rect[1].y = 0;
    rect[2].x = 10; rect[2].y = 10;
    rect[3].x = 0; rect[3].y = 10;
    reversed[0] = rect[3]; reversed[1] = rect[2];
    reversed[2] = rect[1]; reversed[3] = rect[0];
    CHECK(geomaris_polygon_evenodd_contains_i32(rect, 4, 5, 5, &inside) && inside);
    CHECK(geomaris_polygon_winding_number_i32(rect, 4, 5, 5, &winding) && winding == 1);
    CHECK(geomaris_polygon_winding_number_i32(reversed, 4, 5, 5, &winding) && winding == -1);
    CHECK(geomaris_polygon_evenodd_contains_i32(rect, 4, 20, 5, &inside) && !inside);

    /* Vertices and edges are invalid queries; result storage must be untouched. */
    inside = true; winding = 91;
    CHECK(!geomaris_polygon_evenodd_contains_i32(rect, 4, 0, 5, &inside) && inside);
    CHECK(!geomaris_polygon_winding_number_i32(rect, 4, 0, 5, &winding) && winding == 91);
    CHECK(!geomaris_polygon_evenodd_contains_i32(rect, 2, 5, 5, &inside) && inside);
    CHECK(!geomaris_polygon_winding_number_i32(rect, 2, 5, 5, &winding) && winding == 91);
    CHECK(!geomaris_polygon_evenodd_contains_i32(0, 4, 5, 5, &inside) && inside);
    CHECK(!geomaris_polygon_winding_number_i32(rect, 4, 5, 5, 0));
    CHECK(!geomaris_polygon_winding_number_i32(
        rect, (size_t)INT32_MAX + (size_t)1, 5, 5, &winding) && winding == 91);

    for (i = 0; i < 100000u; ++i) {
        int32_t left = bounded(&seed), bottom = bounded(&seed);
        int32_t width = (int32_t)(next_u32(&seed) % 1000000u) + 1;
        int32_t height = (int32_t)(next_u32(&seed) % 1000000u) + 1;
        int32_t right = left + width, top = bottom + height;
        int32_t x = bounded(&seed), y = bounded(&seed);
        int expected = rectangle_strictly_contains(x, y, left, bottom, right, top);
        int boundary = (x == left || x == right) && y >= bottom && y <= top;
        boundary = boundary || ((y == bottom || y == top) && x >= left && x <= right);
        rect[0].x = left; rect[0].y = bottom;
        rect[1].x = right; rect[1].y = bottom;
        rect[2].x = right; rect[2].y = top;
        rect[3].x = left; rect[3].y = top;
        inside = true; winding = 91;
        if (boundary) {
            CHECK(!geomaris_polygon_evenodd_contains_i32(rect, 4, x, y, &inside) && inside);
            CHECK(!geomaris_polygon_winding_number_i32(rect, 4, x, y, &winding) && winding == 91);
        } else {
            CHECK(geomaris_polygon_evenodd_contains_i32(rect, 4, x, y, &inside));
            CHECK(inside == (expected != 0));
            CHECK(geomaris_polygon_winding_number_i32(rect, 4, x, y, &winding));
            CHECK(winding == (expected ? 1 : 0));
        }
    }

    /* General small-coordinate polygons, including concave, repeated-vertex,
     * and self-intersecting paths. Oracle uses direct int64 edge cross products
     * and the horizontal-ray definition rather than the production helper. */
    for (i = 0u; i < 100000u; ++i) {
        geomaris_point_i32 vertices[8];
        size_t count = (size_t)(next_u32(&seed) % 6u) + 3u;
        size_t j;
        int32_t x = (int32_t)(next_u32(&seed) % 4001u) - 2000;
        int32_t y = (int32_t)(next_u32(&seed) % 4001u) - 2000;
        int32_t expected_winding = 91;
        int expected_parity = 0;
        int valid;
        for (j = 0u; j < count; ++j) {
            vertices[j].x = (int32_t)(next_u32(&seed) % 4001u) - 2000;
            vertices[j].y = (int32_t)(next_u32(&seed) % 4001u) - 2000;
        }
        valid = reference_polygon(vertices, count, x, y,
                                  &expected_winding, &expected_parity);
        inside = true; winding = 91;
        if (!valid) {
            CHECK(!geomaris_polygon_evenodd_contains_i32(vertices, count, x, y, &inside) && inside);
            CHECK(!geomaris_polygon_winding_number_i32(vertices, count, x, y, &winding) && winding == 91);
        } else {
            CHECK(geomaris_polygon_evenodd_contains_i32(vertices, count, x, y, &inside));
            CHECK(inside == (expected_parity != 0));
            CHECK(geomaris_polygon_winding_number_i32(vertices, count, x, y, &winding));
            CHECK(winding == expected_winding);
        }
    }
    return 0;
}
