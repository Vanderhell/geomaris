# ESP32-S3 device results

- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36. Firmware used the isolated Manhattan classifier implementation.
- Compile succeeded: 278,763 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- Three repeats of 511 deterministic cases passed (1,533 calls): valid shapes across the 1..8 class/dimension range, maximum full-int32 component distances, exact ties, zero/over-limit dimensions/counts, null sample/centers/output, and 1,500 seeded full-width matrices.
- Independent Python arbitrary-precision L1-distance oracle matched every class index; lowest class won ties. Invalid calls preserved the output sentinel.
- Mean measured call cost was 955.924 cycles (~3.983 us at 240 MHz); maximum observed was 5,879 cycles. Timing excludes USB input parsing and is not a WCET bound.
