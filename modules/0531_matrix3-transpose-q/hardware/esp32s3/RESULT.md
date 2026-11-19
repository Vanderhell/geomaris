# rm_matrix3_transpose_q ? ESP32-S3

## Device and build

- ESP32-S3 Dongle v0.2 at 240 MHz, COM36; Arduino ESP32 core 3.3.10.
- Fresh isolated Arduino build: 311,432 bytes flash (23% of 1,310,720); globals 22,184 bytes (6% of 327,680). Upload and flash verification passed.

## Function and embedded category

Transposes a row-major 3?3 signed Q15 matrix by permuting `[a,b,c,d,e,f,g,h,i]` to `[a,d,g,b,e,h,c,f,i]`. Category: 3D calibration and transform layout conversion. Raw bits and scale are unchanged; exact in-place aliasing is supported and null failures preserve output.

## Device evidence

- 1,689,828 checks passed: each of 65,536 int16 values swept through all nine slots (589,824); endpoint matrix, alias and null cases; 100,000 seeded random matrices; plus one million further matrices. Checked each transpose twice for identity and verified Q45 determinant invariance using the #528 helper.
- Independent Python permutation matched all 1,024 streamed full-width matrices and outputs from the board.
- Five runs of 100,000 calls at 240 MHz: API averaged 911.41 cycles/matrix; explicit direct permutation averaged 859.19, about 6.1% faster in this test loop.
- Three pytest tests and strict GCC C11 test passed. Sanitizers not run on device.

## Use and limits

Useful when repeated matrix layout conversion benefits from one tested alias-safe convention. A one-off transpose can be written as direct assignments or six swaps; the device measurement shows that baseline is modestly faster. The primitive handles only the experimental signed Q15 3?3 type and performs no multiplication or scaling.

## Result

Full int16 slot sweeps, determinant invariance, exact in-place operation, random and million-call checks passed on ESP32-S3; device output matched Python. Since the operation is easy to spell locally and the type remains specialized, retain it isolated. **SPECIALIZED**, not part of the general public API.
