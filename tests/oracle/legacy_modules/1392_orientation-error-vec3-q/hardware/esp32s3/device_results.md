# ESP32-S3 validation: `rm_orientation_error_vec3_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU set to 240 MHz.
- Toolchain: Arduino CLI 1.4.1, ESP32 core 3.3.10. Harness included the isolated candidate and RoundMath quaternion normalize, conjugate, multiply, canonical-sign, hypot, and bearing kernels.
- Harness footprint: 280,955 bytes flash; 21,436 bytes globals.
- Independent Python oracle normalizes in double precision, forms `target * conjugate(current)`, selects the shortest canonical quaternion, then computes the world-frame rotation vector using `2*atan2(norm(v),w) * v/norm(v)`.
- Each run streamed 15,008 quaternion pairs: four directed cases, 12,000 seeded Q1.30 pairs, 1,000 q/−q equivalence groups (four sign combinations each), and four invalid cases. Valid output tolerance was 8 Q16.16 rad codes. Invalid calls had to preserve three output sentinels.

## Results

| Run | Pairs | Valid | Expected rejects | Mismatches | Maximum error | Mean cycles / valid call | Mean time | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 15,008 | 15,004 | 4 | 0 | 1 code | 18,522.71 | 77.178 us | 26,620 cycles |
| 2 | 15,008 | 15,004 | 4 | 0 | 1 code | 18,516.64 | 77.153 us | 22,157 cycles |
| 3 | 15,008 | 15,004 | 4 | 0 | 1 code | 18,512.61 | 77.136 us | 22,197 cycles |

All 45,024 cases passed. The four invalid pairs in every run (zero current, zero target, and two out-of-range cases) were rejected with output unchanged. Maximum measured latency is not a WCET guarantee.

## Host and toolchain checks

- GCC 16.1 strict C99, warnings-as-errors and `-fanalyzer`: C test and differential driver passed.
- Clang 22 GNU-target strict C99: C test and 15,004-case differential driver passed; 1,000 quaternion sign-equivalence groups passed.
- Model witnesses confirmed q/−q canonicalization and that multiplication order/world-frame convention change the result for noncommuting rotations.
- Arduino/Xtensa compile and upload passed. ASan/UBSan unavailable because installed MinGW lacks `libasan` and `libubsan`.
- One host `-O2` benchmark run, 100k calls: 58 ms fixed-point vs 6 ms double quaternion/log reference. Host timing is not a target comparison.

## Embedded use and cost

Useful when a three-axis controller or robotics path specifically needs a sign-invariant, shortest world-frame Q16.16 correction vector. The observed ~77 us per call, 748-byte isolated object text and 240 bytes of own stack (excluding called frames) make it unsuitable for many high-rate loops or small stack budgets. A relative quaternion or scalar orientation distance is cheaper if the control law does not need the full rotation vector. The benchmark's host double implementation was much faster on this machine; choose by target FPU performance and actual loop budget.
