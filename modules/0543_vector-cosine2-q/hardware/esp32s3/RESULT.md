# ESP32-S3 device result: `rm_vector_cosine2_q`

## Device and build

- Board: ESP32-S3 Dongle v0.2, ESP32-S3 rev 0.2 at 240 MHz, COM36.
- Toolchain: Arduino CLI 1.4.1 with Espressif Arduino core 3.3.10.
- Upload and flash hash verification: PASS.
- Complete test sketch: 313,360 bytes flash (23% of 1,310,720) and 22,192 bytes globals (6% of 327,680). These figures include the harness and are not isolated primitive footprint.

## Function and category

Computes `(a·b)/(|a||b|)` for nonzero signed-int16 2D vectors and returns signed Q15 similarity. The integer implementation uses a scaled integer square root and nearest-even quotient rounding. Positive unity saturates at `INT16_MAX`; negative unity is exactly `INT16_MIN`. Null pointers and zero vectors fail without changing output.

Category: fixed-point vector similarity / planar sensor and control diagnostics. It is useful when the caller needs a numeric cosine score in integer-only firmware. If only a threshold or direction sign is needed, a widened dot-product comparison is cheaper; targets with an FPU may prefer floating point.

## Device checks

- PASS: all 2,401 component combinations from the seven signed-int16 endpoint values, including invalid zero vectors.
- PASS: exhaustive `[-8,8]^4` pair domain (83,521 ordered pairs, including zero cases).
- PASS: 200,000 seeded full-int16 vector pairs; argument reversal also produced the identical Q15 result.
- PASS: null pointer, zero-vector failure atomicity, identical, orthogonal, and opposite vectors, and endpoint saturation.
- PASS: 1,024 full-width pairs streamed from the board and compared to an independent Python `Decimal` oracle at 80-digit precision, using exact integer dot/norm products and nearest-even rounding. All outputs were within the one-code contract bound.
- Device reported 485,927 checks and `RMDEVICE|DONE`; maximum observed device-double differential was zero Q15 codes.
- Host: `python -m pytest -q tests` => 2 passed. Strict GCC C11 harness => PASS; maximum differential error zero Q15 codes.

## Timing on device

At 240 MHz, three rounds of 3,000 nonzero seeded pairs were timed with the ESP32-S3 cycle counter and a volatile sink:

- Integer API: 1,464.82 cycles/call average, about 6.10 µs.
- Double `hypot` reference path: 4,807.98 cycles/call average, about 20.03 µs.

The integer path used about 69.5% fewer cycles in this test. The comparison includes each path's calculation after generating the same seeded pairs and skipping zero vectors. Results are specific to this board, toolchain, and harness.

## Assessment

Device evidence supports the endpoint behavior, failure atomicity, symmetry, and one-code result contract for this ESP32-S3 configuration. The calculation is bounded and has no heap or persistent state, but its 64-bit arithmetic and division still cost more than simple dot-product threshold tests. It is suited to firmware that actually consumes a signed Q15 cosine score; it is a narrow 2D contract and has no 3D generalization in this API.

Device verdict: PASS on ESP32-S3 rev 0.2 with this compiler/core configuration. Other boards and compiler configurations remain unmeasured.
