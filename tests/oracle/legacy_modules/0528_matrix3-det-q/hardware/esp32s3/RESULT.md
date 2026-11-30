# rm_matrix3_det_q ? ESP32-S3

## Device and build

- ESP32-S3 Dongle v0.2 at 240 MHz, COM36; Arduino ESP32 core 3.3.10.
- Sketch: 311,632 bytes flash (23% of 1,310,720); globals 22,184 bytes (6% of 327,680). Upload and flash verification passed.

## Function and embedded category

Computes the exact determinant of a row-major signed Q15 3?3 matrix, returned as raw Q45 `int64_t`. Category: 3D transform orientation/volume checks and Q15 calibration frames. Zero indicates exact singularity; sign indicates orientation under the documented ordering. All int16 inputs are valid, and the proven six-product sum fits int64. No rounding, allocation or state.

## Device evidence

- 1,689,829 checks passed: every int16 value swept independently through each of nine positions (589,824); signed endpoint diagonal matrices, duplicate rows and null pointers; 100,000 seeded full-domain matrices; and one million further matrices.
- An independent Python arbitrary-precision six-term permutation expansion matched all 1,024 streamed matrix/determinant pairs from the board.
- Five runs of 100,000 matrices at 240 MHz averaged 815.50 cycles/call for the cofactor API and 785.31 for direct six-term expansion. The named API adds about 3.8% in this loop measurement; no claim is made about application locality or the cost of subsequent determinant use.
- Three pytest tests and strict GCC C11 research regression passed. Sanitizers not run on the MCU.

## Use and limits

Useful when normalized Q15 3D transform code needs an exact signed volume/orientation or singularity check. It returns Q45; it does not normalize, compute an inverse, or assess conditioning. A near-zero but nonzero determinant can still be ill-conditioned. For other scales or wider inputs use an explicitly scaled/wider routine; for one isolated calculation an inline expression is comparable in device cost. The Q15-specific contract is intentionally narrow.

## Result

Full int16 slot sweeps, endpoint properties, random and million-call tests passed, and the board output matched the independent big-int six-term oracle. Runtime is close to direct arithmetic and intermediates are proven bounded. **SPECIALIZED**, retained isolated pending a broader matrix3 API need.
