# ESP32-S3 device validation: rm_lut_merge_segments_u32

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Firmware image: 278,975 bytes flash; 22,972 bytes static RAM for 128-point test arrays and output.

Independent Python oracle keeps endpoints and removes an interior point exactly when adjacent segment slopes are collinear, comparing integer cross-products. Three runs × 550 cases covered counts 0–128, uniform and nonuniform x spacing, collinear/non-collinear y, uint32 y extrema, invalid x (duplicate/decreasing/>65535), capacity boundaries, null pointers, and complete output/written sentinel preservation on errors, plus 256 seeded random tables per run.

| Run | Tables | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 550 | 0 | 6,326.27 | 17,474 |
| 2 | 550 | 0 | 6,336.29 | 17,807 |
| 3 | 550 | 0 | 6,343.86 | 17,352 |

All 1,650 tables matched. Mean 26.36–26.43 us at 240 MHz, across a mix of lengths; observed maximum 17,352–17,807 cycles is not WCET. O(count), two scans, no heap. SPECIALIZED: useful for exact collinear knot removal on nonuniform LUT grids; noisy values retain most knots, and callers must provide enough output capacity.
