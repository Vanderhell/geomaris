# ESP32-S3 result: rm_barycentric_interp_triangle_q

## Status and purpose

**SPECIALIZED**; retained as an isolated experiment. Interpolates one signed Q15 scalar over an int16-coordinate triangle without floating point or heap use.

**Category:** triangle mesh calibration / spatial scalar field interpolation.

## Contract exercised

For nondegenerate vertices A, B, C and a query P inside/on the closed triangle, compute exact barycentric weights and return nearest Q15 integer, ties-to-even, of `(wa*va + wb*vb + wc*vc)/(wa+wb+wc)`. Either triangle orientation is accepted. Collinear geometry, outside query, or null output returns false and preserves output. Convexity bounds the result to the vertex values.

## Device and test evidence

- RoundMath ESP32-S3 Dongle v0.2, COM36, Xtensa LX7 at 240 MHz; Arduino ESP32 core 3.3.10; firmware compiled, flashed, and verified.
- **5,787** device outputs matched an independent Python `Fraction` affine-coordinate oracle, different from the implementation's point-relative cross weights. Cases covered random full-width int16 triangles and values, vertices, integral edge midpoints, random interior/outside points, tie cases, both orientations, degenerate geometry and extreme coordinates.
- Startup verified outside, collinear/degenerate, and null-output failure; sentinel remained unchanged.
- Strict host GCC regression passed **177,147 exhaustive small-grid geometry/value combinations**, 100,000 seeded full-width int16 cases, and **5,151 affine-field reproduction points**. ASan/UBSan unavailable because MinGW runtime libraries are absent.
- Stateless; long-run state testing does not apply.

## Measured cost

- ESP32-S3 averaged **400 cycles/call** (~1.67 µs at 240 MHz) over 10,000 interior samples on a 1000-unit triangle. Cost includes fixed int64 cross products and signed 64-bit division.
- Xtensa GCC `-Os`: `.text` **510 B**, `.data`/`.bss` **0 B**, reported stack **80 B**. No heap or mutable state.
- Complete Arduino image: **310,604 B** flash; globals **22,184 B**; **352,636 B** free heap at startup. Totals include Arduino runtime and serial harness.
- Existing host benchmark: 10M interior calls in 0.218 s on Windows x64 GCC `-O2`; this is not an MCU timing prediction.

## Embedded usefulness

**Useful when:** a triangle mesh represents sensor calibration, spatial sensor fusion, motor/control surfaces, or DSP fields, and a scalar must be interpolated deterministically on a microcontroller without floating point.

**Not useful when:** a rectangular grid supports simpler bilinear interpolation; points outside the triangle need extrapolation; vector values or barycentric weights are needed; coordinates exceed int16; or 64-bit division is too costly. Use a mesh-specific optimized routine in a tight high-rate loop.

## Alternatives, redundancy and limitations

Triangle containment and centroid operations do not interpolate a scalar. A local mesh routine can fuse point lookup and interpolation and avoid general API overhead. This fixed Q15/int16 contract is distinct but narrow; it returns one scalar only and rejects outside points. Caller is responsible for choosing the containing triangle.
