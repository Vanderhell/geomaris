# ESP32-S3 device validation: rm_lut_reduce_points_u32

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Firmware image: 278,763 bytes flash; 22,460 bytes static RAM (harness arrays limited to 128 values/indices).

Independent Python oracle retains endpoints and every interior index where adjacent unsigned-value slopes differ. Three runs of 537 arrays each covered lengths 0–128, constant ramps, every-sample slope changes, extrema, random value patterns, exact and insufficient capacities, null pointers, and output/written sentinels on failure. All output slots were compared to detect partial writes.

| Run | Arrays | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 537 | 0 | 2,452.34 | 7,164 |
| 2 | 537 | 0 | 2,442.54 | 6,880 |
| 3 | 537 | 0 | 2,452.66 | 7,006 |

All 1,611 arrays matched. Mean is 10.18–10.22 us at 240 MHz, across many short and zero-length inputs; maximum observed 6,880–7,164 cycles is not WCET. O(count) with two scans, no heap; output may approach input size for noisy data. SPECIALIZED: useful for reducing piecewise-linear LUT knot count when slopes remain repeated; poor fit for noisy tables and requires caller-provided index capacity.
