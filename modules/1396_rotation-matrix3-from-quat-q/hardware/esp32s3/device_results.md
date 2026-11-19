# ESP32-S3 validation: `rm_rotation_matrix3_from_quat_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU set to 240 MHz.
- Toolchain: Arduino CLI 1.4.1, ESP32 core 3.3.10; production matrix conversion and quaternion normalization.
- Harness footprint: 279,995 bytes flash; 21,436 bytes globals.
- Each run streamed 12,007 inputs: four unit basis quaternions, one diagonal, one mixed signed-extreme tuple, 12,000 seeded full-width `int32_t` tuples, and the all-zero invalid tuple.
- Independent Python Decimal oracle used 90-digit precision to normalize and evaluate the matrix identities, rounded half-even to Q1.30. Valid result tolerance: 24 codes. Every matrix also had row norms and pairwise row orthogonality checked.

## Results

| Run | Quaternions | Valid | Rejects | Mismatches | Maximum Decimal error | Mean cycles / valid call | Mean time | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 12,007 | 12,006 | 1 | 0 | 4 codes | 3,989.85 | 16.6244 us | 15,062 cycles |
| 2 | 12,007 | 12,006 | 1 | 0 | 4 codes | 4,045.25 | 16.8552 us | 8,174 cycles |
| 3 | 12,007 | 12,006 | 1 | 0 | 4 codes | 4,063.96 | 16.9332 us | 8,195 cycles |

All 36,021 inputs passed. The zero quaternion was rejected in each run with the 9-element matrix sentinel unchanged. Maximum observed latency is not a WCET guarantee.

## Host and toolchain checks

- GCC 16.1 strict C99, warnings-as-errors and `-fanalyzer`: tests and differential driver passed.
- Clang 22 GNU-target strict C99: tests and differential driver passed with maximum error 4 codes.
- Host differential covered 12,006 arbitrary nonzero tuples, including `INT32_MIN` and `INT32_MAX` patterns; matrix norm/orthogonality properties passed.
- Arduino/Xtensa compile and upload passed. ASan/UBSan unavailable because MinGW lacks `libasan` and `libubsan`.
- GCC `-O2` host benchmark: 10k generations 2 ms, 1M precomputed matrix applies 7 ms, 1M quaternion rotations 186 ms. Direct quaternion rotation normalizes per call; this repeated-point comparison favors matrix reuse and is not an MCU timing guarantee.

## Embedded use and cost

Useful when one attitude rotates many sensor, camera, or world-frame vectors, or when downstream fixed-point code consumes a row-major matrix. Generation cost is about 16.8 us on this ESP32-S3, so reuse the matrix. For one vector or quaternion-native state, direct quaternion rotation avoids matrix creation/storage. A hardware DSP/FPU may change the tradeoff on another target. Output uses 36 bytes; the reported firmware footprint includes its harness.
