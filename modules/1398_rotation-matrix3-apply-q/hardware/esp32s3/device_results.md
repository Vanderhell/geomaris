# ESP32-S3 validation: `rm_rotation_matrix3_apply_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU set to 240 MHz.
- Toolchain: Arduino CLI 1.4.1, ESP32 core 3.3.10; production apply routine and checked signed addition.
- Harness footprint: 279,019 bytes flash and 21,436 bytes globals.
- Each run streamed 20,004 matrix/vector pairs: four directed overflow, nearest-even, and identity cases; 15,000 seeded arbitrary full-width pairs; and 5,000 independently generated unit-quaternion rotation matrices with bounded Q1.30 vectors.
- Python arbitrary-precision oracle modeled sequential signed-int64 overflow, nearest-even division by 2^30, and int32 result range. Alternate cases exercised output/vector aliasing; failed calls had to preserve output.

## Results

| Run | Cases | Expected rejects | Mismatches | All-case mean cycles | All-case mean time | Rotation mean time | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 | 20,004 | 10,694 | 0 | 498.93 | 2.0789 us | 2.7395 us | 3,422 cycles |
| 2 | 20,004 | 10,694 | 0 | 498.78 | 2.0782 us | 2.7290 us | 3,764 cycles |
| 3 | 20,004 | 10,694 | 0 | 500.08 | 2.0837 us | 2.7393 us | 3,360 cycles |

All 60,012 outputs and status codes matched exactly. All 5,000 representative rotation applications per run succeeded; arbitrary full-width matrices/vectors include many expected overflow rejections. Both in-place successes and in-place failure preservation passed. Peak latency is observed, not a WCET guarantee.

## Host and toolchain checks

- GCC 16.1 strict C99, warnings-as-errors and `-fanalyzer`: C tests and oracle differential passed.
- Clang 22 GNU-target strict C99: C tests and the 15,002-case full-width oracle differential passed exactly.
- The C suite covered null pointers, identity, signed 90-degree rotation, ties-to-even, output overflow, intermediate sum overflow, output preservation, and vector aliasing.
- Arduino/Xtensa compile and upload passed. ASan/UBSan unavailable because MinGW lacks `libasan` and `libubsan`.
- Host GCC `-O2` benchmark: 1M precomputed matrix applies 38 ms vs 1M quaternion rotations 181 ms. This is a host-specific repeated-transform comparison; it does not represent MCU FPU/DSP behavior.

## Embedded use and cost

Useful when a Q1.30 matrix is reused over many sensor/world vectors, because matrix application avoids normalizing the quaternion for every vector. Representative bounded rotation inputs averaged about 2.73 us on the ESP32-S3. A one-off point with quaternion state may be simpler through `rm_quat_rotate_vec3_q`. Arbitrary matrices are accepted, and checked sequential sums intentionally reject int64 overflow even if later terms might mathematically cancel it. Output is atomic and may alias the input vector.
