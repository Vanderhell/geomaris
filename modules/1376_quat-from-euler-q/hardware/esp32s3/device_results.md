# ESP32-S3 validation: `rm_quat_from_euler_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; isolated Euler composition and production axis-angle, quaternion-multiply, and normalize helpers.
- Harness footprint: 282,115 bytes flash; 21,524 bytes globals.
- Each run included five directed phases, the complete 4×4×4 cardinal phase grid, and 12,000 seeded full-width phase triples. The independent host oracle used the documented active intrinsic XYZ/extrinsic ZYX equations and double-precision trigonometry; tolerance is 24 Q1.30 component codes.

## Results

| Run | Phase triples | Mismatches | Maximum oracle error | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|
| 1 | 12,069 | 0 | 17 codes | 24,644.51 | 102.685 us | 28,161 cycles |
| 2 | 12,069 | 0 | 17 codes | 24,661.14 | 102.755 us | 27,495 cycles |
| 3 | 12,069 | 0 | 17 codes | 24,667.69 | 102.782 us | 28,259 cycles |

All 36,207 calls passed the componentwise tolerance. Timing is measured around the function, excludes serial transfer, and is not a WCET guarantee.

## Embedded use and cost

Useful for converting operator-entered orientation settings or protocol/storage Euler triples into quaternion state where the active intrinsic XYZ/extrinsic ZYX convention exactly matches the caller. At about 103 us per conversion and 208 bytes host-reported own stack (plus helper frames), it belongs in setup or an infrequent supervisory path, not a high-rate control loop. It is bounded and allocation-free. Use direct quaternion updates or a target-specific shared-trig implementation when latency matters. Harness footprint includes Arduino/USB and test code.

## Verification

GCC strict C99/analyzer, C property test, 12,069 host differential cases, strict-convention cardinal grid, Arduino/Xtensa build/upload, and three repeated device/oracle runs passed. The existing driver was corrected from an empty `{}` initializer to standard C99 `{0}` to allow `-pedantic -Werror`. ASan/UBSan are unavailable in the installed MinGW toolchain; no sanitizer pass is claimed.
