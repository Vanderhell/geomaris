# ESP32-S3 device result: `rm_vector_angle3_q`

## Device and build

- Board: ESP32-S3 Dongle v0.2, ESP32-S3 rev 0.2 at 240 MHz, COM36.
- Toolchain: Arduino CLI 1.4.1 with Espressif Arduino core 3.3.10.
- Upload and flash hash verification: PASS.
- Complete test sketch: 315,352 bytes flash (24% of 1,310,720) and 22,192 bytes globals (6% of 327,680). These are harness totals, not isolated primitive footprint.

## Function and category

Returns the unsigned smaller angle between two nonzero signed Q15 3D vectors, encoded as Q0.32 turns in `[0, 1/2]`. It forms exact widened dot and cross products, scales the cross norm, uses integer square root, then a fixed-point CORDIC. It has no heap or floating-point dependency. Null pointers and zero vectors fail without changing the output.

Category: fixed-point 3D geometry / vector direction comparison. Embedded use includes occasional IMU, orientation, motor-frame, or calibration diagnostics on integer-only targets. The contract omits orientation sign and does not assess near-zero magnitude or measurement uncertainty.

## Device checks

- PASS: all 116,964 ordered nonzero pairs from the Cartesian product of seven signed-int16 endpoint component values.
- PASS: all 15,625 ordered pairs in the `[-2,2]^3` cube, including zero-vector invalid-input behavior.
- PASS: 50,000 seeded full-int16 3D pairs checked against the device double `sqrt+atan2` oracle; all nonzero pairs also checked for argument-order symmetry.
- PASS: 512 full-width pairs streamed from the board and matched to Python's independent arbitrary-integer dot/cross, square-root, and `atan2` calculation. The host verifier regenerated every input pair from the fixed seed.
- PASS: same-direction, perpendicular, opposite, zero-vector, and null-output cases.
- Device reported 232,595 checks and `RMDEVICE|DONE`; maximum observed error against the device oracle was 12 Q0.32 codes (allowed 64).
- Host: `python -m pytest -q tests` => 2 passed. Strict GCC C11 differential harness => PASS, maximum error 12 codes.

## Timing on device

At 240 MHz, three rounds of 1,500 nonzero seeded pairs were measured using the ESP32-S3 cycle counter and a volatile result sink:

- Integer CORDIC API: 4,526.74 cycles/call average, about 18.86 µs.
- Double `sqrt+atan2` plus Q0.32 conversion: 5,830.44 cycles/call average, about 24.29 µs.

For this board and harness, the integer CORDIC path used about 22% fewer cycles than the double-precision math path. Both timed paths skipped zero vectors before the call. Results may differ substantially on MCUs with hardware floating point or a CORDIC peripheral.

## Assessment

The device tests support the error limit, symmetry, and invalid-input behavior on this ESP32-S3 build, including signed endpoint combinations and a seeded full-width stream. The implementation fits integer-only 3D diagnostics where Q15 inputs and Q0.32 turns are useful. Its integer square root and CORDIC remain expensive for high-rate loops; coarse threshold checks can compare geometry directly at lower cost.

Device verdict: PASS on ESP32-S3 rev 0.2 with this compiler/core configuration. Other boards and compiler configurations remain unmeasured.
