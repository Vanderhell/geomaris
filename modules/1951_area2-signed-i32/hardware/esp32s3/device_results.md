# ESP32-S3 device results

- Board: ESP32-S3 over USB-Serial/JTAG on COM36; CPU fixed at 240 MHz.
- Firmware: Arduino-ESP32 3.3.10, using the production C source.
- Three deterministic runs of 20,006 full-range int32 triangles (60,018 total); each result was compared with Python's arbitrary-precision determinant and exact sign/magnitude conversion.
- Coverage includes full-domain positive and negative determinants whose magnitude exceeds INT64_MAX, zero/collinear cases, winding reversal, and 20,000 seeded random tuples per run.
- Result: all three runs PASS, zero mismatches.
- Mean execution: 0.51018, 0.50850, and 0.50952 microseconds (about 122 cycles at 240 MHz). Maximum observed: 3,161, 1,202, and 1,205 cycles; the first run had a likely interrupt outlier. Observed maxima are not WCET claims.
- Whole test sketch footprint: 278,783 bytes program storage (21% of 1,310,720), 21,436 bytes global RAM (6% of 327,680); includes runtime and serial harness.
- Upload/reset succeeded. The target validates full int32 coordinate differences and uint64 sign/magnitude output on-device.
