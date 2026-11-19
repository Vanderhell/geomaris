# ESP32-S3 device validation — rm_geo_lon_wrap_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated implementation was compiled and uploaded. Arduino reports 278,407 bytes program storage and 21,436 bytes global/static RAM. The serial harness measures the pure wrap operation and returns the normalized signed Q16.16 value with its cycle count.

## Differential test

Three seeded runs were compared against Python's arbitrary-precision Euclidean modulo reference. Each run exhaustively checks all 65,536 signed int16 inputs, then 17 directed int32 extrema/antimeridian/multi-turn cases and 100,000 seeded full-int32 values. The oracle verifies the half-open range and modulo equivalence.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3702c0de | 165,553 | 0 | 142.42 | 4,539 |
| 0x3702c0df | 165,553 | 0 | 142.08 | 5,948 |
| 0x3702c0e0 | 165,553 | 0 | 145.78 | 4,717 |
| Total | 496,659 | 0 | — | 5,948 |

Mean latency was 0.592–0.607 microseconds at 240 MHz. The maximum observed is not a WCET guarantee. All outputs matched, including +180° mapping to -180° and negative modulo correction.

## Embedded use

Useful for GNSS/GPS longitude normalization and fixed-point waypoint/map storage when coordinates are east-positive Q16.16 degrees and the desired interval is `[-180°,180°)`. It is stateless and bounded; constant-divisor modulo cost depends on compiler lowering. Do not use longitude wrapping to repair questionable sensor data or to normalize latitude. For radians or another scale, use that representation's explicit period; float geodesy may be clearer when already in use.
