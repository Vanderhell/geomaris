# ESP32-S3 device result: `rm_vector_reflect3_q`

## Device and build

- Board: ESP32-S3 Dongle v0.2, ESP32-S3 rev 0.2 at 240 MHz, COM36.
- Toolchain: Arduino CLI 1.4.1 with Espressif Arduino core 3.3.10.
- Upload and flash hash verification: PASS.
- Complete test sketch: 312,804 bytes flash (23% of 1,310,720) and 22,192 bytes globals (6% of 327,680); figures include the harness.

## Function and category

Reflects signed-int16 Q15 vector `a` across the plane whose nonzero normal is `b`: `a[i] - 2*b[i]*dot(a,b)/dot(b,b)`, with one nearest-even rounding step per final component. This is plane reflection; reflection around the normal axis is a different operation. Null pointers, zero normal, or any unrepresentable result fail without changing output. Zero source is valid.

Category: fixed-point 3D geometry / plane collision response and control. Embedded uses include reflecting motion or sensor vectors at a plane boundary where Q15 semantics and an explicit output-range failure are appropriate. Rounded projection composition can produce different results at ties, and the caller must handle rejected outputs.

## Device checks

- PASS: all 117,649 input pairs over seven signed-int16 endpoint component values.
- PASS: exhaustive `[-3,3]^3` source/normal pairs (117,649), including zero normals.
- PASS: 100,000 seeded full-int16 pairs matched the exact integer-rational reference; successful outputs met the plane-reflection residual bound.
- PASS: 512 board outputs/status values matched the Python arbitrary-precision rational oracle with exact nearest-even rounding and atomic rejection checks.
- PASS: axis-plane example, the one-round composition counterexample `a=(1,0,0), b=(1,1,0)`, zero normal, overflow rejection, null pointers, and output aliasing either input.
- Device reported 335,307 checks: 272,789 accepted and 62,509 rejected cases, plus nine explicit direct checks. It completed without numerical mismatch.
- Host: `python -m pytest -q tests` => 2 passed. Strict GCC C11 `__int128` differential harness => PASS.

## Timing on device

Three rounds of 3,000 seeded vectors were timed at 240 MHz with the cycle counter:

- API: 1,053.69 cycles/call average, about 4.39 µs.
- Direct exact-rational reference formulation: 1,057.98 cycles/call average, about 4.41 µs.

The measured difference is below 0.5%, so this run shows no meaningful speed difference. Input generation and success-only sink consumption were included in both paths.

## Assessment

The ESP32-S3 results support the one-round plane-reflection contract, nearest-even results, output-range rejection, and alias behavior. The operation has a narrow but real embedded geometry use; keep it specialized because the plane-versus-axis meaning must be explicit and the three 64-bit divisions are costly on smaller cores. Prefer a wider result type if rejection is undesirable.

Device verdict: PASS on ESP32-S3 rev 0.2 with this compiler/core configuration. Other MCU/compiler configurations remain unmeasured.
