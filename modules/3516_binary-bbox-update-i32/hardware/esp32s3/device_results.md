# ESP32-S3 device results

- Primitive: `rm_binary_bbox_update_i32` (ACCEPTED), maintains an incremental closed AABB for a stream of int32 points using caller-owned state.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,711 bytes flash and 21,436 bytes globals; accumulator state is caller-owned.
- Three runs each checked 100,004 valid point updates (300,012 total) and two invalid calls. Every intermediate min/max matched a Python arbitrary-precision running-extrema oracle. Inputs included all four int32 corner combinations and 100,000 seeded full-width coordinate pairs/run; null-state and inverted-state rejection were checked, with invalid state unchanged.
- Mean measured latency across valid and invalid calls: 0.86857, 0.80372, and 0.85216 us/call. Maximum observed: 4,635, 4,785, and 4,603 cycles; maxima are not WCET guarantees.
- Compile, flash verification, and device differential checks passed. The state remains constant-size regardless of stream length; no heap or input history is needed.
- Useful for embedded object tracking, scan accumulation, and streaming geometry where points arrive incrementally. Recompute from a point array if the full array is already stored and only one bounding box is needed. Caller must zero-initialize state; the helper validates inverted initialized bounds but cannot detect arbitrary memory corruption.
