# ESP32-S3 validation: `rm_quat_inverse_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; firmware calls the isolated research implementation.
- Harness footprint: 281,051 bytes flash; 21,532 bytes globals.
- Streamed all 14,412 host differential vectors with their independent 100-digit Decimal oracle result and expected status.

## Results

| Run | Vectors | Mismatches | Maximum component error | Mean cycles/vector | Mean time/vector | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|
| 1 | 14,412 | 0 | 0 codes | 6,757.7 | 28.157 us | 11,450 cycles |
| 2 | 14,412 | 0 | 0 codes | 6,763.3 | 28.180 us | 11,096 cycles |
| 3 | 14,412 | 0 | 0 codes | 6,744.8 | 28.103 us | 11,083 cycles |

All 43,236 calls matched status and output exactly, including zero-norm rejection, tiny-input overflow rejection, and full signed extrema. Maximum observed latency was 11,450 cycles (47.71 us). Timing measures the candidate call and is not a WCET guarantee.

## Embedded use and cost

Useful for inverting non-unit fixed-point quaternions in low-rate transform or calibration code when a general inverse is needed and floating point is unavailable or undesired. The ESP32-S3 cost is about 28.1 us per quaternion, with a bounded fixed-work quotient search and 128-bit pair arithmetic implemented portably from 64-bit operations. This is unsuitable for a tight interrupt or fast attitude loop; unit quaternions should use conjugation instead, and an FPU can make floating-point inverse substantially faster.

## Verification

GCC strict C99/analyzer properties, all 14,412 host Decimal differential vectors, four Decimal model tests, Clang-CL `/W4 /WX`, Arduino/Xtensa build/upload, and all 43,236 board/oracle comparisons passed. ASan/UBSan remain unavailable in the MinGW toolchain, as recorded in the candidate result.
