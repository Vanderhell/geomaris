# ESP32-S3 device result: `rm_vector_clamp_mag3_q`

## Device and build

- Board: ESP32-S3 Dongle v0.2, ESP32-S3 rev 0.2 at 240 MHz, COM36.
- Toolchain: Arduino CLI 1.4.1 with Espressif Arduino core 3.3.10.
- Upload and flash hash verification: PASS.
- Complete test sketch: 313,240 bytes flash (23% of 1,310,720) and 22,200 bytes globals (6% of 327,680); these are harness totals.

## Function and category

Clamps a signed Q15 3D vector to a nonnegative signed-Q15 Euclidean radius. Inputs already inside the radius are unchanged; outside inputs scale each component by `cap / ceil(sqrt(x²+y²+z²))` and truncate toward zero. This guarantees output norm no greater than `cap`. Null pointers and negative caps fail atomically; zero vector and zero cap are valid.

Category: fixed-point 3D radial limiting for robotics, IMU/sensor-fusion, velocity commands, and control vectors requiring a strict magnitude cap. It provides a spherical bound; per-component clipping instead provides a box. The conservative integer result is not the nearest point.

## Device checks

- PASS: 375 endpoint-vector/cap combinations: all 125 vectors from `{INT16_MIN,-1,0,1,INT16_MAX}^3` at caps 0, 1, and `INT16_MAX`.
- PASS: all 44,217 vectors in `[-8,8]^3` for caps 0 through 8.
- PASS: three full signed-int16 component sweeps (196,608 cases) with the other components fixed and varying caps.
- PASS: 100,000 seeded full-int16 3D vectors with nonnegative caps; exact integer output reference, squared-radius postcondition, and radial deviation bound.
- PASS: 512 streamed full-width rows matched Python arbitrary-precision squares and `math.isqrt` ceiling-root scaling exactly.
- PASS: zero/in-range identity, zero cap, null pointers, negative-cap failure atomicity, and in-place output aliasing.
- Maximum observed radial deficit from the ideal capped radius: 2,540 milli-units (2.540 raw Q15 units), under the 3-unit bound.
- Device reported 341,207 checks, 341,200 corpus successes, zero rejected corpus inputs, and `RMDEVICE|DONE`; seven direct invalid/alias/identity checks were also run.
- Host: `python -m pytest -q tests` => 2 passed. Strict GCC C11 research harness => PASS.

## Timing on device

Five rounds of 3,000 seeded vectors were timed at 240 MHz:

- Integer API: 982.52 cycles/call average, about 4.09 µs.
- Double-precision square-root scaling path: 3,663.89 cycles/call average, about 15.27 µs.

The integer API used about 73% fewer cycles in this ESP32-S3 run. Both paths include input generation and output consumption; an MCU with hardware floating point may have different results.

## Assessment

The hardware run confirms the 3D radius guarantee, integer ceiling-root scaling, and tested error bound for this board/compiler. This is useful when firmware needs to constrain a 3D fixed-point vector by Euclidean magnitude. A squared-norm guard is cheaper for pass/fail-only cases, and a box clamp is simpler when independent axis limits are intended. Three 64-bit divisions and conservative scaling remain material costs.

Device verdict: PASS on ESP32-S3 rev 0.2 with this compiler/core configuration. Other MCU/compiler configurations remain unmeasured.
