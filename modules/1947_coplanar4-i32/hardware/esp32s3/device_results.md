# ESP32-S3 device results

- Board: ESP32-S3, USB-Serial/JTAG on COM36, CPU fixed at 240 MHz.
- Firmware: Arduino-ESP32 3.3.10; isolated experiment implementation compiled into the sketch.
- Device-side validation: three seeded runs, 20,004 quadruples per run (60,012 total), independently checked against Python arbitrary-precision determinant arithmetic.
- Coverage per run: four directed boundary/degenerate examples, 10,000 unconstrained full-width int32 quadruples, and 10,000 exact coplanar constructions.
- Result: all three runs PASS; 0 mismatches.
- Mean call time: 7.14045, 7.13091, and 7.12761 microseconds (about 1,711–1,714 cycles at 240 MHz).
- Maximum observed call time: 8,079, 2,929, and 2,937 cycles. The first run contains a large timing outlier, likely an interrupt; these observations are not a WCET guarantee.
- Whole test sketch footprint: 279,831 bytes program storage (21% of 1,310,720); 21,436 bytes global RAM (6% of 327,680). This includes the Arduino/USB test harness and is not the isolated primitive footprint.
- Upload succeeded and device was reset after programming. No target stack high-water measurement was taken; host stack estimates remain in the candidate result.

The timings confirm this exact wide-domain predicate is viable for occasional embedded geometry checks on this board, but too costly for a high-rate path without further target-specific optimization.
