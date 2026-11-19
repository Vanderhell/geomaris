# ESP32-S3 validation: `rm_quat_integrate_gyro_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; isolated integrator composed with production normalization, hypot, axis-angle, and multiplication helpers.
- Harness footprint: 282,911 bytes flash; 21,580 bytes globals.
- Each run streamed three directed zero/single-axis steps and 12,000 seeded full-width orientation/rate/interval cases. A host double-precision quaternion differential oracle allowed 512 component codes and compared antipodal orientations as equivalent. Then the device performed 100,000 in-place steps at 1 rad/s around body Z with 1 ms intervals and compared final orientation with the closed-form 100-radian rotation.

## Results

| Run | One-step cases | Mismatches | Maximum oracle error | Mean one-step cycles | Mean one-step time | Maximum observed | Long-run steps | Long-run mean cycles/step | Long-run maximum | Final component error |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 12,003 | 0 | 366 codes | 16,921.37 | 70.506 us | 28,934 cycles | 100,000 | 14,296.53 | 15,527 cycles | 279,470 codes |
| 2 | 12,003 | 0 | 366 codes | 16,922.13 | 70.509 us | 20,660 cycles | 100,000 | 14,296.59 | 15,863 cycles | 279,470 codes |
| 3 | 12,003 | 0 | 366 codes | 16,927.53 | 70.531 us | 20,630 cycles | 100,000 | 14,296.56 | 15,862 cycles | 279,470 codes |

All 36,009 individual calls passed the 512-code oracle limit; no expected input was rejected. Across 300,000 long-run updates the final state was repeatable and remained within 279,470 component codes of the exact constant-rate orientation (approximately 0.00026 rad angular drift in the documented host comparison). This measured drift is specific to this trajectory and is not a global error bound. Cycle times exclude serial streaming and are not WCET guarantees.

## Embedded use and cost

Useful for a simple bounded-rate body-frame gyro propagation step when approximately 59.6 us/update and the measured accumulated quantization drift fit the estimator budget. It is not a complete sensor-fusion estimator: it has no bias correction, accelerometer/magnetometer feedback, covariance, or timestamp-jitter handling. Avoid rates whose update period cannot accommodate the measured cost; the function is stateless but callers feed state back. Harness footprint includes Arduino/USB and test code.

## Verification

GCC strict C99/analyzer, C boundary/property tests, 100,000-step host long-run test, 12,003 host double-oracle vectors, strict Clang-CL, Arduino/Xtensa build/upload, 36,009 device/oracle single steps, and 300,000 repeated device updates passed. ASan/UBSan remain unavailable in the installed MinGW toolchain; no sanitizer pass is claimed.
