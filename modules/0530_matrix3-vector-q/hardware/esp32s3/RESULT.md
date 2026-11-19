# rm_matrix3_vector_q ? ESP32-S3

## Device and build

- ESP32-S3 Dongle v0.2 at 240 MHz, COM36; Arduino ESP32 core 3.3.10.
- Sketch: 311,716 bytes flash (23% of 1,310,720); globals 22,184 bytes (6% of 327,680). Upload and flash verification passed.

## Function and embedded category

Multiplies a row-major 3?3 signed Q15 matrix by a signed Q15 vector, returning three int32 Q15 results. Each dot product is accumulated exactly in int64, then rounded nearest-even at Q15 scale. Category: normalized 3D sensor, motor-control, orientation and calibration transforms. Stateless; no heap or table.

## Device evidence

- 1,689,833 checks passed: all 65,536 int16 values in each of nine matrix slots against a half-scale vector (589,824); signed endpoint/max-product case; five positive/negative half-way rounding cases; null and output-preservation cases; 100,000 seeded full-Q15 matrices/vectors; and one million more.
- Independent Python arbitrary-precision dot products and nearest-even rounding matched 1,024 streamed full-domain board inputs exactly.
- Five runs of 100,000 transforms at 240 MHz averaged 1,241.08 cycles/call for the checked API and 1,263.67 for the inline dot/rounding reference. Input generation and loop overhead are included; this near-equality does not imply a material speed advantage.
- Three pytest tests and strict GCC C11 candidate regression passed. Sanitizers not run on device.

## Use and limitations

Useful for fixed normalized Q15 3D transforms without floating point, particularly where int16 input range is sufficient and int32 output avoids intermediate narrowing. It has nine int16 multiplies and int64 accumulation, so target timing should be measured in the actual control path. It offers no configurable scale or saturation mode; use a broader matrix/vector representation where input range or Q format varies. For one-off transforms, local dot products are comparable in measured cost.

## Result

Physical ESP32-S3 output matched the independent big-int oracle; coefficient sweeps, actual signed ties, endpoints, invalid pointers and million-call stability passed. The exact contract is credible but limited to Q15. **SPECIALIZED**, kept in research and not integrated into the general public API.
