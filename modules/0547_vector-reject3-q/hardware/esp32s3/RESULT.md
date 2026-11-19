# ESP32-S3 device result: `rm_vector_reject3_q`

## Device and build

- Board: ESP32-S3 Dongle v0.2, ESP32-S3 rev 0.2 at 240 MHz, COM36.
- Toolchain: Arduino CLI 1.4.1 with Espressif Arduino core 3.3.10.
- Upload and flash hash verification: PASS.
- Complete test sketch: 312,432 bytes flash (23% of 1,310,720) and 22,192 bytes globals (6% of 327,680); totals include the harness.

## Function and category

Returns the component of signed-int16 Q15 vector `a` perpendicular to nonzero target `b`, using the direct exact rational formula `a[i] - b[i] * dot(a,b) / dot(b,b)` and rounding each final component once to nearest-even. It rejects a result if any component does not fit int16 and leaves output unchanged. A zero source is valid and returns zero. This one-round definition differs from rounding a projection first and subtracting afterward.

Category: fixed-point 3D geometry / perpendicular residual for sensor processing, control, and collision geometry. Use it when the perpendicular vector itself is needed and exact rounding/rejection semantics matter. A cross product has a different scale and direction contract; a perpendicularity predicate is cheaper if no residual vector is needed.

## Device checks

- PASS: 117,649 ordered input pairs from seven signed-int16 endpoint component values.
- PASS: exhaustive `[-3,3]^3` source/target pairs (117,649), including invalid zero targets.
- PASS: 100,000 seeded full-int16 pairs checked against an independently written direct rational oracle and a residual-dot bound of half the target L1 magnitude.
- PASS: 512 streamed pairs matched Python exact integer arithmetic and quotient/remainder nearest-even rounding, including exact success/reject status and output preservation.
- PASS: zero source, zero target, out-of-range atomic rejection, null arguments, aliasing output with an input, and the one-round composition counterexample `a=(1,0,0), b=(1,1,0)`.
- Device reported 335,307 checks and `RMDEVICE|DONE`; its checked corpus recorded 319,314 accepted and 15,985 rejected cases, plus eight explicit direct checks.
- Host: `python -m pytest -q tests` => 2 passed. Strict GCC C11 harness with `__int128` rational oracle => PASS.

## Timing on device

Three rounds of 3,000 seeded pairs were timed at 240 MHz using the ESP32-S3 cycle counter:

- API: 1,085.40 cycles/call average, about 4.52 µs.
- Direct exact-rational reference formulation: 1,088.60 cycles/call average, about 4.54 µs.

These results are indistinguishable at this harness resolution. Both paths included the same input generation and consumed output only on success.

## Assessment

The device checks support the one-round nearest-even contract, representability failure, aliasing behavior, and approximate perpendicularity for this build. The specialized API is useful when fixed-point firmware needs the actual perpendicular residual. A wider output format can avoid range rejection; floating point can be simpler where available. It is not a replacement for a signed cross product or a threshold-only test.

Device verdict: PASS on ESP32-S3 rev 0.2 with this compiler/core configuration. Other MCU/compiler combinations remain unmeasured.
