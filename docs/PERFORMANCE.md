# Performance and memory

## ESP32-S3 validation firmware

The validation firmware was built with ESP-IDF v5.5.1 for an ESP32-S3 revision v0.2, configured for 240 MHz and compiled with `-O3`. Its complete app image is 363,872 bytes (0x58d60). This is the entire ESP-IDF test application, test harness and linked library code; it is not an isolated Geomaris library-size measurement.

Per-API cycle counts, isolated library flash contribution, static RAM contribution and stack high-water usage were not measured. The test runner stack was configured to 24,576 bytes after the default stack produced a post-run overflow diagnostic; the larger configured stack completed all 60 test programs without an overflow. This configured allocation is not a measured stack-usage bound.
