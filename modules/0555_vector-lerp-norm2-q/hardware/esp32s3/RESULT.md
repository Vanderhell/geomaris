# ESP32-S3 device result: `rm_vector_lerp_norm2_q`

## Device and build

- Board: ESP32-S3 Dongle v0.2, ESP32-S3 rev 0.2 at 240 MHz, COM36.
- Toolchain: Arduino CLI 1.4.1 with Espressif Arduino core 3.3.10.
- Upload and flash hash verification: PASS.
- Complete test sketch: 315,184 bytes flash (24% of 1,310,720) and 22,200 bytes globals (6% of 327,680); totals include the harness.

## Function and category

Performs 2D Q15 normalized linear interpolation (nlerp) using Q0.16 `t` in `[0,65536]`. It first nearest-even rounds each weighted component, rejects if the rounded interpolant norm is below 8192 raw units, rounds the integer norm to nearest, then normalizes to symmetric Q15 with nearest-even rounding. Invalid pointers, `t > 65536`, and near-zero results fail without modifying output.

Category: fixed-point direction interpolation / planar steering and gradual direction blending. It is useful for direction vectors when constant angular speed is unnecessary. It does not preserve magnitude during interpolation and has a deliberately rejected near-antipodal region; use shortest-angle interpolation for predictable angular progression.

## Device checks

- PASS: 10,000 endpoint-vector/t cases across `{INT16_MIN,-1,0,1,INT16_MAX}` components and 16 t boundaries, including `t=65537` rejection.
- PASS: 6,561 ordered source/target pairs from `[-4,4]^2`, each checked at 16 t positions (104,976 cases).
- PASS: 100,000 seeded full-int16 vector pairs and Q0.16 parameters against the device exact integer-rational oracle.
- PASS: 512 streamed cases exactly matched Python quotient/remainder nearest-even interpolation, integer norm rounding, normalized output, validity, and output-preservation oracle.
- PASS: endpoints, exact antipodal midpoint rejection, invalid t, zero/null behavior, and diagonal midpoint normalization.
- Device reported 214,984 checks: 97,196 successful and 117,780 rejected cases, plus eight explicit direct checks; no mismatch occurred.
- Maximum observed L1 component error against the ideal normalized rounded interpolant: 3.575 raw Q15 codes (test bound 4).
- Host: `python -m pytest -q tests` => 2 passed. Strict GCC C11 500,000-case differential harness and boundary harness => PASS; host run measured maximum error 0.245 code on its seeded corpus.

## Timing on device

Five rounds of 3,000 seeded vector pairs and parameters were timed at 240 MHz:

- Integer nlerp API: 1,601.42 cycles/call average, about 6.67 µs.
- Double `hypot` nlerp reference: 4,903.38 cycles/call average, about 20.43 µs.

The integer implementation used about 67% fewer cycles in this board build. Both paths included the same input generation and consumed output components on success. Hardware floating point can change this comparison.

## Assessment

The hardware checks support the exact nearest-even and failure contracts, and the seeded corpus stayed within the four-code L1 ideal-error test bound. The integer implementation is useful for no-FPU planar direction blending when its cancellation threshold and nonconstant angular speed fit the application. Ordinary lerp is simpler when magnitude should be preserved; angle/rotation interpolation is clearer when angular progression matters.

Device verdict: PASS on ESP32-S3 rev 0.2 with this compiler/core configuration. Other MCU/compiler configurations remain unmeasured.
