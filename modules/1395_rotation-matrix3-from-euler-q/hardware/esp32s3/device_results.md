# ESP32-S3 validation: `rm_rotation_matrix3_from_euler_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU set to 240 MHz.
- Toolchain: Arduino CLI 1.4.1, ESP32 core 3.3.10; candidate plus the isolated 1376 Euler-to-quaternion implementation and production quaternion kernels.
- Harness footprint: 281,347 bytes flash; 21,436 bytes globals.
- Each run streamed five directed orientations and 12,000 seeded full-width Euler triples. The oracle directly computes double-precision trigonometric quaternion composition `qz*qy*qx`, then converts to the row-major matrix. Error limit: 80 Q1.30 codes.
- For each matrix, all three row norms and pairwise row dot products were checked for orthogonality.

## Results

| Run | Matrices | Oracle/property failures | Maximum coefficient error | Mean cycles/call | Mean time | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|
| 1 | 12,005 | 0 | 41 codes | 26,364.03 | 109.850 us | 34,503 cycles |
| 2 | 12,005 | 0 | 41 codes | 26,355.33 | 109.814 us | 30,898 cycles |
| 3 | 12,005 | 0 | 41 codes | 26,379.83 | 109.916 us | 30,805 cycles |

All 36,015 matrices passed the independent oracle and row orthogonality checks. Maximum observed latency is not a WCET guarantee.

## Host and toolchain checks

- GCC 16.1 strict C99, warnings-as-errors and `-fanalyzer`: C tests and 12,005-case differential driver passed.
- Clang 22 GNU-target strict C99: C tests and differential driver passed with the same 41-code maximum error.
- Arduino/Xtensa compile and upload passed. ASan/UBSan unavailable because MinGW lacks `libasan` and `libubsan`.
- Host `-O2` benchmark: 10k matrix generations 8 ms, 1M local matrix applies 7 ms, and 1M quaternion rotations 173 ms. Workloads differ in output format; matrix generation is worthwhile only when reused for multiple vectors.

## Embedded use and cost

Useful at a configuration boundary when firmware requires this exact active intrinsic XYZ/extrinsic ZYX convention and will apply one matrix to many Q1.30 points. At roughly 110 us per generation on this ESP32-S3, it is not suitable for a high-rate loop that rebuilds the matrix every iteration. The quaternion representation is usually preferable when already available; direct quaternion vector rotation avoids the 36-byte matrix and its setup when rotating one vector. There is no production 3D matrix apply API in RoundMath, which keeps this endpoint specialized.
