# ESP32-S3 validation: `rm_quat_angle_error_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; isolated angle-error implementation with production normalization, conjugation, Hamilton product, and 3D hypot helpers.
- Harness footprint: 282,111 bytes flash; 21,532 bytes globals.
- Per run: five directed identical/antipodal/orthogonal/zero cases, 28 tiny near-zero/near-antipodal perturbations, and 12,000 seeded full-width quaternion pairs. A host 100-digit Decimal normalization and double `atan2` oracle checked every angle within 24 Q0.32 phase codes.

## Results

| Run | Pairs | Expected rejects | Mismatches | Maximum phase error | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 | 12,033 | 1 | 0 | 12 codes | 12,673.22 | 52.805 us | 22,571 cycles |
| 2 | 12,033 | 1 | 0 | 12 codes | 12,744.26 | 53.101 us | 21,124 cycles |
| 3 | 12,033 | 1 | 0 | 12 codes | 12,754.20 | 53.142 us | 21,014 cycles |

All 36,099 calls passed the documented error bound. The zero-quaternion case was rejected and preserved its sentinel. Maximum observed latency is not a WCET bound.

## Embedded use and cost

Useful for numeric orientation-error telemetry or slow supervisory diagnostics that need a phase value and shortest sign-invariant distance. At about 53 us on this 240 MHz ESP32-S3, it is not suitable for a high-rate attitude loop. If only a threshold decision is needed, compare absolute normalized quaternion dot against a cosine threshold instead of computing an angle. The function is stateless and allocation-free. Footprint includes Arduino/USB test harness.

## Verification

GCC strict C99/analyzer, candidate properties, 12,033 host differential pairs, strict Clang-CL helper compilation, Arduino/Xtensa build/upload, and three repeated device-oracle runs passed. ASan/UBSan are unavailable in the installed MinGW toolchain; no sanitizer pass is claimed.
