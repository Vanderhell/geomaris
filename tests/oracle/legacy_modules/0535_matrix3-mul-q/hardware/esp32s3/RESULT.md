# rm_matrix3_mul_q ? ESP32-S3

## Device and build

- ESP32-S3 Dongle v0.2 at 240 MHz, COM36; Arduino ESP32 core 3.3.10.
- Sketch: 312,204 bytes flash (23% of 1,310,720); globals 22,184 bytes (6% of 327,680). Upload and flash verification passed.

## Function and embedded category

Multiplies two row-major 3?3 signed Q15 matrices. Each result cell is an exact three-term int64 dot product rounded nearest-even after division by 32768. The operation fails atomically if any rounded result does not fit int16; exact aliasing of either or both inputs is supported. Category: fixed-point transform composition for sensor fusion, motor/control frames and 3D calibration.

## Device evidence

- 2,295,280 checks passed: 1,179,648 sparse coefficient sweeps across every int16 value in all left and right slots; 15,625 small dot-product combinations; signed endpoint/overflow, null and alias cases; 100,000 seeded full-domain matrix pairs; and one million additional pairs.
- Independent Python big-integer dot products and ties-to-even rounding matched 1,024 streamed full-width matrix pairs. 519 overflowed; each preserved all nine output sentinels.
- Five runs of 50,000 small-input products at 240 MHz: direct matrix product averaged 1,637.70 cycles/call; composition through three `rm_matrix3_vector_q` calls averaged 1,613.60. The composition was about 1.5% faster in this run, effectively similar cost; it does not include int16 narrowing checks or the same aggregate atomic result contract.
- Two pytest tests and strict GCC C11 candidate test passed. Sanitizers not run on device.

## Use and limits

Useful for recurring Q15 transform composition where one named operation can enforce shared nearest-even behavior and all-nine-cell range atomicity. This Q15 format cannot represent exact +1.0; valid products may still overflow int16. Repeated products are not associative due to per-product rounding. Three matrix-vector calls are a tested alternative when their wider int32 outputs and caller-managed narrowing policy are acceptable. Wider dynamic range needs a wider format or floating point.

## Result

ESP32-S3 sparse sweeps, small exact cases, overflow atomicity, aliasing, million-call stability and the independent Python oracle all passed. The MCU timing is close to the existing matrix-vector composition, not a major speed gain; the distinction is the matrix-product API and its atomic narrowing contract. **SPECIALIZED**, retained with the experimental Q15 matrix3 family.
