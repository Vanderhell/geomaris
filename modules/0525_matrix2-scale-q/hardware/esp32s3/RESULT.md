# rm_matrix2_scale_q ? ESP32-S3

## Device and build

- ESP32-S3 Dongle v0.2 at 240 MHz, COM36; Arduino ESP32 core 3.3.10.
- Sketch: 311,792 bytes flash (23% of 1,310,720); globals 22,184 bytes (6% of 327,680). Upload and flash verification passed.

## Function and category

Scales each element of a 2?2 signed fixed-point matrix by `factor_q / 2^frac_bits`, rounds nearest with ties to even, and fails atomically if any rounded result is outside int32. Supports signed factors and `frac_bits` 0..31; no allocation/state. Category: fixed-point calibration and transform coefficient scaling.

## Device evidence

- 3,330,620 checks passed: exhaustive `value,factor ? [-64,64]` for all 32 fractional-bit counts at each matrix slot (2,130,048 cases); 567 signed endpoint/factor/scale combinations; invalid scales, aliasing, ties and endpoints; 200,000 random full-width cases; and one million additional random calls.
- Python arbitrary-precision product/divmod ties-to-even oracle matched 1,024 streamed full-width rows. 970 overflowed, and each preserved all four output sentinels.
- Five runs of 100,000 calls at 240 MHz for nonnegative Q16 factors `[0,65536]`: generic matrix scaler averaged 721.53 cycles/matrix; four Q16 `rm_one_pole_smoother_q` calls from zero state averaged 442.22 cycles/matrix, about 63% faster for that common restricted case.
- Three pytest tests and strict GCC C11 candidate regression passed. Sanitizers not run on the MCU.

## Use and trade-offs

Use when a 2?2 matrix needs signed or variable-format gains, controlled ties-to-even rounding, and atomic overflow handling. For nonnegative Q16 `[0,1]` scaling, the existing scalar smoother is faster on this device. Powers-of-two or compile-time factors may use simpler local shifts. The generic API?s 64-bit scaling and all-or-nothing checks carry measurable cost; use a wider representation if overflow should be deferred, or saturation if that is the desired policy.

## Result

The on-device exhaustive, full-width random, long-run and independent big-int checks passed. The benchmark confirms that the narrower Q16 alternative is materially cheaper for its domain, while generic signed factors and all 32 scales remain useful in narrower cases. **SPECIALIZED**, retained in research only.
