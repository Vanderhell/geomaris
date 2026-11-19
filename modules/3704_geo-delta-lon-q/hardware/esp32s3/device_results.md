# ESP32-S3 device validation — rm_geo_delta_lon_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated implementation was compiled and uploaded. Arduino reports 278,419 bytes program storage and 21,436 bytes global/static RAM. The harness records the exact signed longitude delta and call cycles.

## Differential test

Three seeded runs were checked against Python arbitrary-precision Euclidean modulo. Each run exhaustively tests 262,144 pairs from the signed reduced-code grid, then nine directed antimeridian, antipode, equal-value and int32-extreme cases, followed by 100,000 seeded full-int32 input pairs. The oracle enforces the canonical `[-180°,180°)` code range.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3704c0de | 362,153 | 0 | 160.98 | 5,963 |
| 0x3704c0df | 362,153 | 0 | 159.91 | 6,727 |
| 0x3704c0e0 | 362,153 | 0 | 159.36 | 4,804 |
| Total | 1,086,459 | 0 | — | 6,727 |

Mean latency was 0.664–0.671 microseconds at 240 MHz. The maximum is observed only and is not a WCET guarantee. All pairs matched, including differences spanning the full int32 range and exact antipodes mapping to -180°.

## Embedded use

Useful for antimeridian-aware shortest longitude differences in fixed-point waypoint/navigation code, including unnormalized Q16.16 values. Widen-before-subtract and Euclidean modulo avoid signed overflow and negative-remainder errors. This is a coordinate delta, not distance or bearing; do not substitute it for geodesic calculations. Use the simpler longitude-wrap helper when normalizing one value, or native floating-point geography if the application already uses it.
