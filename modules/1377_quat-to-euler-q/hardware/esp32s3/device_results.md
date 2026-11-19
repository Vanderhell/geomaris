# ESP32-S3 validation: `rm_quat_to_euler_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; isolated conversion plus production quaternion normalizer.
- Harness footprint: 282,071 bytes flash; 21,524 bytes globals.
- Each run included identity, zero, ±90-degree pitch, 32 constructed singular/mixed roll-yaw cases, and 15,000 seeded full-width quaternions. Host double-precision trigonometric equations checked wrapped phase differences within 256 Q0.32 codes.

## Results

| Run | Quaternions | Expected rejects | Mismatches | Maximum circular phase error | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 | 15,036 | 1 | 0 | 104 codes | 16,050.74 | 66.878 us | 19,548 cycles |
| 2 | 15,036 | 1 | 0 | 104 codes | 16,033.38 | 66.806 us | 20,071 cycles |
| 3 | 15,036 | 1 | 0 | 104 codes | 16,044.44 | 66.852 us | 19,986 cycles |

All 45,108 calls passed. The all-zero quaternion was rejected and preserved its output sentinel each run. Gimbal branches used the documented `roll=0` convention. The observed maximum latency is not a WCET guarantee.

## Embedded use and cost

Useful for displaying or exporting roll/pitch/yaw in a slow diagnostic or configuration path when the consumer expects active intrinsic XYZ/extrinsic ZYX. It costs about 66.8 us per call on this 240 MHz ESP32-S3 and uses 112 bytes own host-reported stack plus helper stack. Avoid high-rate control paths near gimbal lock; retaining quaternion state avoids Euler singularity amplification. Harness footprint includes Arduino/USB test support.

## Verification

GCC strict C99/analyzer, 10,000 C range properties, 15,036 host differential vectors, strict Clang-CL, Arduino/Xtensa build/upload, and three repeated device/oracle runs passed. ASan/UBSan are unavailable in the installed MinGW toolchain; no sanitizer pass is claimed.
