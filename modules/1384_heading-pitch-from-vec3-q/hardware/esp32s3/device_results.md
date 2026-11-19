# ESP32-S3 validation: `rm_heading_pitch_from_vec3_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; integrated public projection API with production bearing and hypot functions.
- Harness footprint: 281,219 bytes flash; 21,516 bytes globals.
- Each run included ten directed axes, poles, tiny mixed-component vectors, zero, and 15,000 seeded Q1.30 vectors. Independent host Python double `atan2`/`hypot` computed expected heading and pitch; heading was compared circularly, each with a 24-code tolerance.

## Results

| Run | Vectors | Expected rejects | Mismatches | Max heading error | Max pitch error | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 15,010 | 1 | 0 | 6 codes | 6 codes | 8,275.40 | 34.481 us | 13,202 cycles |
| 2 | 15,010 | 1 | 0 | 6 codes | 6 codes | 8,277.13 | 34.488 us | 11,915 cycles |
| 3 | 15,010 | 1 | 0 | 6 codes | 8,280.66 | 34.503 us | 10,907 cycles |

All 45,030 calls passed. The zero vector was rejected with both output sentinels preserved. Vertical vectors used heading zero by convention. Maximum observed latency is not a WCET guarantee.

## Embedded use and cost

Useful when integer-only firmware needs heading and pitch from a bounded direction vector for sensors, calibration, or diagnostics. It costs about 34.5 us on this 240 MHz ESP32-S3 because it uses CORDIC bearing calculations and integer hypot. Avoid tight high-rate control loops that cannot fit this latency; use target-specific trig or a faster representation when available. Harness footprint includes Arduino/USB and test code.

## Verification

GCC strict C99/analyzer, production boundary tests, 15,010 host oracle cases, strict Clang-CL, Arduino/Xtensa build/upload, and three repeated device/oracle runs passed. ASan/UBSan are unavailable in the installed MinGW toolchain; no sanitizer pass is claimed.
