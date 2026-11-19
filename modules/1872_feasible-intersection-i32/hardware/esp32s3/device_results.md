# ESP32-S3 device validation ? rm_feasible_intersection_i32

- ESP32-S3 QFN56 rev v0.2, Arduino core 3.3.10, 240 MHz, COM36. Production source/header compiled; firmware upload/hash verified.
- Sketch footprint: 278,523 B flash (21%), 21,436 B global RAM (6%), including harness/runtime.
- Three runs ? 30,032 interval/mode cases (90,096 total): directed full-range/singleton/adjacent/disjoint/inverted intervals and 30,000 seeded full-width endpoint tuples each. Device modes exercise distinct valid outputs, aliased output pointers, null lower output, and null upper output.
- Independent Python max-lower/min-upper closed-interval oracle; failures must preserve both output sentinels.

| Run | Cases | Mismatches | Mean time/call | Max cycles |
|---:|---:|---:|---:|---:|
| 1 | 30,032 | 0 | 0.12109 us | 1,104 |
| 2 | 30,032 | 0 | 0.12161 us | 1,110 |
| 3 | 30,032 | 0 | 0.12074 us | 1,112 |

All 90,096 results and failure atomicity checks matched. Useful for intersecting closed feasible ranges in calibration, control, and constraint filtering without endpoint arithmetic or overflow. It explicitly rejects disjoint/inverted input and aliased outputs. For one local check a direct max/min is equivalent, but the reusable checked API handles full int32 endpoints and output validation. ACCEPTED remains supported. Stateless; no long-run test applies.
