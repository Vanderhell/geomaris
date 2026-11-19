# ESP32-S3 device result: `rm_vector_project3_q`

## Device and build

- Board: ESP32-S3 Dongle v0.2, ESP32-S3 rev 0.2 at 240 MHz, COM36.
- Toolchain: Arduino CLI 1.4.1 with Espressif Arduino core 3.3.10.
- Upload and flash hash verification: PASS.
- Complete test sketch: 312,288 bytes flash (23% of 1,310,720) and 22,192 bytes globals (6% of 327,680); totals include the harness.

## Function and category

Projects a signed-int16 Q15 3D vector `a` onto nonzero target `b`. Each component is `round_even(b[i] * dot(a,b) / dot(b,b))`. It returns three Q15 values on success; null pointers, a zero target, or any unrepresentable rounded component fail atomically without modifying output. A zero source vector is valid and maps to zero.

Category: fixed-point 3D geometry / vector decomposition. Embedded uses include control and sensor-fusion calculations that need a projection and require a precise failure when the Q15 result cannot fit. The caller must choose a fallback for rejected output; saturation is not part of this contract.

## Device checks

- PASS: 117,649 ordered input pairs formed from seven signed-int16 endpoint component values.
- PASS: exhaustive `[-3,3]^3` source/target pairs (117,649), including zero targets.
- PASS: 100,000 seeded full-int16 pairs checked against a separately written exact integer-rational reference, with successful outputs also checked against the half-denominator-unit rounding error bound.
- PASS: 512 full-width pairs streamed over USB and independently verified by Python exact integer arithmetic, quotient/remainder ties-to-even rounding, representability decisions, and output-preservation checks.
- PASS: null pointers, zero source and target, overflow rejection atomicity, and output aliasing either input.
- Device reported 335,305 checks: 328,384 ordinary cases accepted and 6,914 rejected; seven additional explicit invalid/alias/zero-source cases were included. No mismatch or device failure occurred.
- Host: `python -m pytest -q tests` => 2 passed. Strict GCC C11 exact-rational/alias harness => PASS.

## Timing on device

Three rounds of 3,000 seeded pairs were measured at 240 MHz:

- Production API: 1,037.04 cycles/call average, about 4.32 µs.
- Direct exact rational reference formulation: 1,045.77 cycles/call average, about 4.36 µs.

The 0.8% difference is within the noise and overhead of this short harness; there is no meaningful speed difference shown here. Both paths include the same input generation and only consume output on success.

## Assessment

The board supports the exact rounding, range rejection, failure atomicity, and aliasing contract for this build. Its precise projection result is useful when a fixed-point 3D calculation needs the vector itself and cannot silently saturate. A wider output format or normalized-vector pipeline may suit other systems better; if only a threshold is needed, a direct dot comparison avoids the three divisions.

Device verdict: PASS on ESP32-S3 rev 0.2 with this compiler/core configuration. Other MCU/compiler combinations remain unmeasured.
