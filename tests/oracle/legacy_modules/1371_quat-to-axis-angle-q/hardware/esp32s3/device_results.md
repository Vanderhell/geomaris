# ESP32-S3 validation: `rm_quat_to_axis_angle_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10. Firmware called the isolated conversion plus production normalization and 3D hypot helpers.
- Harness footprint: 281,523 bytes flash; 21,532 bytes globals.
- Per run: eight directed identity, antipodal, 180-degree canonical-sign, mixed, and zero cases plus 12,000 deterministic full-width quaternions. Python normalization and `atan2` oracle checked every output; permitted difference is 20 raw output codes.

## Results

| Run | Vectors | Expected rejects | Mismatches | Maximum oracle error | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 | 12,008 | 2 | 0 | 12 codes | 11,080.35 | 46.168 us | 15,771 cycles |
| 2 | 12,008 | 2 | 0 | 12 codes | 11,083.75 | 46.182 us | 16,127 cycles |
| 3 | 12,008 | 2 | 0 | 12 codes | 11,079.42 | 46.164 us | 15,359 cycles |

All 36,024 calls passed the tolerance. Both zero-quaternion records were rejected per run and retained the sentinel result. The reported maximum is observed latency and does not establish a worst-case bound.

## Embedded use and cost

This specialized conversion is useful for infrequent quaternion telemetry, human-readable diagnostics, or configuration import/export on firmware that requires fixed-point semantics. At about 46.2 us per conversion and 144 bytes host-reported stack, it is unsuitable for high-rate motor/attitude loops and tight stack budgets. Keep quaternion form when possible; use floating `sqrt`/`atan2` on FPU systems. It is stateless and allocation-free. Harness footprint includes Arduino/USB code, not just the isolated function.

## Verification

GCC strict C99/analyzer properties, 12,008 host oracle comparisons, four Python model tests, strict Clang-CL for conversion/helpers, Arduino/Xtensa build/upload, and three repeated device/oracle runs passed. ASan/UBSan are unavailable in the installed MinGW toolchain; no sanitizer pass is claimed.
