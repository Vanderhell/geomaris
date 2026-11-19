# rm_matrix2_condition_hint_q ? ESP32-S3

## Device and build

- ESP32-S3 Dongle v0.2 at 240 MHz, COM36; Arduino ESP32 core 3.3.10.
- Sketch: 311,488 bytes flash (23% of 1,310,720); globals 22,184 bytes (6% of 327,680). Upload and flash verification passed.

## Function and embedded category

Returns a scale-free Q16 quality hint for a 2?2 int32 matrix. It power-of-two normalizes entries to signed 15-bit magnitudes, truncating small values, then returns nearest-even `65536*abs(det(Q))/sum(Q[i]^2)`, in `[0,32768]`. Category: infrequent integer-only calibration/geometry diagnostics. A zero output means the quantized matrix is singular; it is not proof that the original matrix is singular or a bound on condition number.

## Device evidence

- 1,648,072 checks passed: all 7? signed endpoint combinations; all 17? matrices in `[-8,8]`; all signed int16 values at each slot with high-dynamic-range context (262,144); explicit zero/balanced/rank-one cases and null pointers; 300,000 seeded full-int32 matrices; and one million more.
- Independent Python arbitrary-precision normalization, determinant, norm and exact quotient/remainder rounding matched 1,024 streamed full-width board inputs.
- Five runs of 100,000 calls at 240 MHz averaged 1,318.33 cycles/call, about 5.49 ?s. This is for diagnostic sampling; there is no identical production MCU alternative. A double-precision unquantized ratio would have different semantics and is not presented as a direct benchmark.
- Two pytest tests and strict GCC C11 candidate regression passed. Sanitizers not run on device.

## Use and limitations

Use only as a nonbinding, infrequent quality indicator when deterministic integer behavior is desired. Normalization truncation can erase small entries and produce zero for a nonsingular original matrix. Do not use it to certify singularity/invertibility, gate safety-critical actuation, or replace an application's scale-aware threshold/error budget. The 64-bit products and division make it unsuitable as a high-rate per-sample check; a floating-point condition estimate or solver-specific diagnostics may be more appropriate when available.

## Result

Boundary, exhaustive small-domain, int16 sweep, random, million-call and independent Python big-int checks passed on ESP32-S3. Runtime is measurable but reasonable for infrequent diagnostics; output is explicitly a quantized hint only. **SPECIALIZED**, retained as a research diagnostic rather than a safety or solve predicate.
