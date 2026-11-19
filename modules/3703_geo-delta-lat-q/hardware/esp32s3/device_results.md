# ESP32-S3 device validation — rm_geo_delta_lat_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated implementation was compiled and uploaded. Arduino reports 278,459 bytes program storage and 21,436 bytes global/static RAM. The harness checks both the exact signed delta and unchanged sentinel behavior for invalid inputs and null output.

## Differential test

Three deterministic runs were compared with an independent Python integer subtraction/domain oracle. Each run covers the 9×9 lattice at latitude limits, adjacent codes, zero and just-outside values; directed int32 extrema, poles and null output; and 50,000 seeded pairs drawn from the valid latitude range with occasional full-int32 invalid values.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3703c0de | 50,086 | 0 | 37.68 | 4,116 |
| 0x3703c0df | 50,086 | 0 | 35.20 | 4,346 |
| 0x3703c0e0 | 50,086 | 0 | 41.96 | 3,849 |
| Total | 150,258 | 0 | — | 4,346 |

Mean latency was 0.147–0.175 microseconds at 240 MHz. Maximum observed is not a WCET guarantee. All valid differences and failure-preservation checks matched the oracle.

## Embedded use

Useful for validating and subtracting north-positive Q16.16 latitude codes in GNSS/waypoint firmware before local-coordinate calculations. The legal domain proves the result is bounded to ±180° in codes, and the operation requires no heap or floating point. If inputs have already been validated, direct subtraction is simpler. This is not a geodesic-distance function, does not wrap longitude, and does not accept deliberately unwrapped latitude; float/radian stacks should use their native geographic contracts.
