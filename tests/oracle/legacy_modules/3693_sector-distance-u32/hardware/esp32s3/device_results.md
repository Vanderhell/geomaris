# ESP32-S3 device validation — rm_sector_distance_u32

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated implementation was compiled and uploaded. Arduino reports 278,363 bytes program storage and 21,436 bytes global/static RAM. The harness records the returned uint32 distance and cycle count for each pair.

## Differential test

Three deterministic runs were checked against a Python arbitrary-precision modular-distance oracle. Each includes all 65,536 pairs from a 256-point reduced ring, eight directed equal/adjacent/wrap/antipode cases, and 50,000 seeded full-width uint32 pairs.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3693c0de | 115,544 | 0 | 21.24 | 4,331 |
| 0x3693c0df | 115,544 | 0 | 23.21 | 4,296 |
| 0x3693c0e0 | 115,544 | 0 | 21.55 | 4,332 |
| Total | 346,632 | 0 | — | 4,332 |

Mean latency was 0.088–0.097 microseconds at 240 MHz. Maximum observed is not a WCET bound. Equal endpoints produce zero and antipodes produce exactly 2^31, matching the unsigned shortest-distance definition.

## Embedded use

Useful for heading/phase error magnitude, rotary encoder proximity, and circular hysteresis thresholds where direction is not needed. It is a tiny, allocation-free unsigned operation that safely handles the antipode. Use signed phase-unwrapping when direction matters, with a defined antipode policy; use physical-angle conversion when units are required. For one local comparison the direct modular expression may suffice.
