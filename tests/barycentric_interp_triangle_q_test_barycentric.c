#include <stddef.h>
#include <geomaris/geomaris_barycentric_interp_triangle_q.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t rng = 0x863C1A4u;
static uint32_t next_u32(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng;
}
static int16_t from_bits(uint16_t bits)
{
    return bits <= (uint16_t)INT16_MAX ? (int16_t)bits
                                       : (int16_t)((int32_t)bits - 65536);
}
static int64_t cross_ref(int32_t ax, int32_t ay, int32_t bx, int32_t by,
                         int32_t px, int32_t py)
{
    return ((int64_t)px - ax) * ((int64_t)by - ay) -
           ((int64_t)py - ay) * ((int64_t)bx - ax);
}
/* Independent affine-coordinate oracle: p = a + u(b-a) + v(c-a). */
static bool oracle(int16_t ax, int16_t ay, int16_t va,
                   int16_t bx, int16_t by, int16_t vb,
                   int16_t cx, int16_t cy, int16_t vc,
                   int16_t px, int16_t py, int16_t *out)
{
    int64_t den = cross_ref(ax, ay, bx, by, cx, cy);
    int64_t un, vn, wa, wb, wc, weighted, q, rem, mag;
    if (den == 0) return false;
    un = cross_ref(ax, ay, px, py, cx, cy);
    vn = cross_ref(ax, ay, bx, by, px, py);
    if (den < 0) { den = -den; un = -un; vn = -vn; }
    if (un < 0 || vn < 0 || un + vn > den) return false;
    wb = un; wc = vn; wa = den - un - vn;
    weighted = wa * va + wb * vb + wc * vc;
    q = weighted / den; rem = weighted % den;
    mag = rem < 0 ? -rem : rem;
    if (mag > den - mag || (mag == den - mag && q % 2 != 0))
        q += weighted < 0 ? -1 : 1;
    *out = (int16_t)q;
    return true;
}

int main(void)
{
    static const int32_t grid[] = {-1, 0, 1};
    static const int16_t scalar[] = {INT16_MIN, -1, INT16_MAX};
    int16_t expected;
    uint32_t tested = 0u;
    size_t ia, ib, ic, ip, iq, iv, iw, iz;
    for (ia = 0u; ia < 9u; ++ia) for (ib = 0u; ib < 9u; ++ib)
        for (ic = 0u; ic < 9u; ++ic) for (ip = 0u; ip < 9u; ++ip)
            for (iq = 0u; iq < 3u; ++iq) for (iv = 0u; iv < 3u; ++iv)
                for (iw = 0u; iw < 3u; ++iw) {
                    int16_t ax = (int16_t)grid[ia % 3u], ay = (int16_t)grid[ia / 3u];
                    int16_t bx = (int16_t)grid[ib % 3u], by = (int16_t)grid[ib / 3u];
                    int16_t cx = (int16_t)grid[ic % 3u], cy = (int16_t)grid[ic / 3u];
                    int16_t px = (int16_t)grid[ip % 3u], py = (int16_t)grid[ip / 3u];
                    int16_t out = 1234;
                    bool valid = oracle(ax, ay, scalar[iq], bx, by, scalar[iv],
                                        cx, cy, scalar[iw], px, py, &expected);
                    assert(geomaris_barycentric_interp_triangle_q(
                        ax, ay, scalar[iq], bx, by, scalar[iv], cx, cy, scalar[iw],
                        px, py, &out) == valid);
                    if (valid) {
                        int16_t minv = scalar[iq] < scalar[iv] ? scalar[iq] : scalar[iv];
                        int16_t maxv = scalar[iq] > scalar[iv] ? scalar[iq] : scalar[iv];
                        if (scalar[iw] < minv) minv = scalar[iw];
                        if (scalar[iw] > maxv) maxv = scalar[iw];
                        assert(out == expected && out >= minv && out <= maxv);
                    } else assert(out == 1234);
                    ++tested;
                }
    for (iz = 0u; iz < 100000u; ++iz) {
        int16_t ax = from_bits((uint16_t)next_u32()), ay = from_bits((uint16_t)next_u32());
        int16_t bx = from_bits((uint16_t)next_u32()), by = from_bits((uint16_t)next_u32());
        int16_t cx = from_bits((uint16_t)next_u32()), cy = from_bits((uint16_t)next_u32());
        int16_t px = from_bits((uint16_t)next_u32()), py = from_bits((uint16_t)next_u32());
        int16_t va = from_bits((uint16_t)next_u32()), vb = from_bits((uint16_t)next_u32());
        int16_t vc = from_bits((uint16_t)next_u32()), out = 321, ref = 0;
        bool valid = oracle(ax, ay, va, bx, by, vb, cx, cy, vc, px, py, &ref);
        assert(geomaris_barycentric_interp_triangle_q(ax, ay, va, bx, by, vb, cx, cy, vc,
                                                 px, py, &out) == valid);
        if (valid) assert(out == ref); else assert(out == 321);
        ++tested;
    }
    for (int16_t x = 0; x <= 100; ++x) for (int16_t y = 0; y <= 100 - x; ++y) {
        int16_t out;
        assert(geomaris_barycentric_interp_triangle_q(0, 0, 0, 100, 0, 100,
                                                 0, 100, 200, x, y, &out));
        assert(out == x + 2 * y);
    }
    {
        int16_t out = 123;
        assert(!geomaris_barycentric_interp_triangle_q(0,0,1, 1,1,2, 2,2,3, 1,1, &out) && out == 123);
        assert(!geomaris_barycentric_interp_triangle_q(0,0,1, 1,0,2, 0,1,3, 2,2, &out) && out == 123);
        assert(!geomaris_barycentric_interp_triangle_q(0,0,1, 1,0,2, 0,1,3, 0,0, NULL));
    }
    printf("barycentric tests passed: exhaustive+seeded=%lu\n", (unsigned long)tested);
    return 0;
}
