# ESP32-S3 device result: `rm_vector_cosine3_q`

## Device and build

- Board: ESP32-S3 Dongle v0.2, ESP32-S3 rev 0.2 at 240 MHz, COM36.
- Toolchain: Arduino CLI 1.4.1 with Espressif Arduino core 3.3.10.
- Upload and flash hash verification: PASS.
- Complete test sketch: 313,216 bytes flash (23% of 1,310,720) and 22,192 bytes globals (6% of 327,680); these figures include the harness.

## Function and category

Computes the signed cosine similarity of two nonzero three-component int16 vectors and returns Q15. It uses widened dot and squared-norm products, a scaled integer square root, and nearest-even quotient rounding. Positive one saturates at `INT16_MAX`; negative one maps to `INT16_MIN`. Invalid pointers or zero vectors fail without changing the output.

Category: fixed-point 3D vector similarity / orientation and sensor-fusion diagnostics. Use it when firmware needs a numeric cosine score without floating point. A dot-product threshold is cheaper when only coarse alignment matters; normalized vectors can also reuse an existing dot product.

## Device checks

- PASS: 116,964 ordered pairs from all nonzero 3D vectors formed by seven signed-int16 endpoint component values.
- PASS: all 15,625 ordered pairs in `[-2,2]^3`, including zero-vector failures.
- PASS: 100,000 seeded full-int16 3D pairs against the device square-root reference; argument reversal produced identical results.
- PASS: 512 full-width pairs streamed over USB and independently checked with Python exact integer dot/norm products and an 80-digit Decimal square root and nearest-even oracle. All outputs were within the one-code contract bound.
- PASS: same, opposite, perpendicular, zero-vector, output-preservation, and null-output cases.
- Device reported 332,594 checks, `RMDEVICE|DONE`, and maximum device-reference error of 1 Q15 code.
- Host: `python -m pytest -q tests` => 2 passed. Strict GCC C11 differential harness => PASS; maximum error 1 code.

## Timing on device

At 240 MHz, three rounds of 1,500 nonzero seeded pairs were measured with the ESP32-S3 cycle counter and a volatile sink:

- Integer API: 1,609.92 cycles/call average, about 6.71 µs.
- Double `sqrt` reference path: 3,586.16 cycles/call average, about 14.94 µs.

The integer API used about 55% fewer cycles in this board test. The exact comparison depends on target floating-point support, compiler, and calling context.

## Assessment

The tests support the one-code numerical bound, reversal symmetry, endpoint saturation, and invalid-input behavior on this target. The no-FPU 3D contract is useful for occasional orientation diagnostics when the caller needs a cosine value. The API is specialized: its 64-bit arithmetic and division are unnecessary for simple threshold decisions, and floating point may be preferable on other MCUs.

Device verdict: PASS on ESP32-S3 rev 0.2 with this compiler/core configuration. Other boards and compiler configurations remain unmeasured.
