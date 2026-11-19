# rm_matrix3_scale_q ? ESP32-S3

## Device and build

- ESP32-S3 Dongle v0.2 at 240 MHz, COM36; Arduino ESP32 core 3.3.10.
- Sketch: 312,052 bytes flash (23% of 1,310,720); globals 22,184 bytes (6% of 327,680). Upload and flash verification passed.

## Function and embedded category

Scales all nine signed Q15 matrix entries by `factor_q / 2^frac_bits`, rounds nearest-even, and rejects the whole result if any rounded entry leaves int16 range. Valid factor scale is 0..31 bits; exact in-place alias is supported. Category: fixed-point 3D calibration/orientation matrix gains.

## Device evidence

- 4,203,015 checks passed: exhaustive 65,536 input values in all nine slots under five factors (2,949,120 cases); 53,856 endpoint/factor/scale structured combinations; 36 explicit positive/negative tie cases plus invalid/null/alias cases; 200,000 seeded full-matrix cases; and one million further random matrices.
- Independent Python big-integer multiplication/divmod ties-to-even oracle matched 1,024 streamed full-width device rows. Of those, 958 overflowed; all preserved the complete output sentinel.
- Five runs of 100,000 matrices at 240 MHz with factor `24576/32768`: checked matrix API averaged 1,690.30 cycles/call; inline per-element round-even scaling averaged 567.32 cycles/call, about 3? faster for this no-overflow workload. The aggregate API validates all nine narrowed results and guarantees all-or-nothing failure; cost is material.
- Three pytest tests and strict GCC C11 candidate regression passed. Sanitizers not run on device.

## Use and limits

Use only when signed/wide-format factors, nearest-even semantics and whole-matrix failure atomicity are needed for this experimental Q15 3?3 type. For repeated common gains, inline element operations are substantially faster on this MCU; a caller may also avoid materializing the scaled matrix. The API does not saturate, and the 64-bit product/rounding plus nine range checks consume measurable cycles and ROM.

## Result

All on-device sweep, structured boundary, tie, full-width fuzz, million-call, and independent Python oracle checks passed. Measurement confirms the convenience/atomicity contract has substantial overhead versus direct scaling. **SPECIALIZED**, retained in the isolated matrix3 experiment family, not integrated into the general public API.
