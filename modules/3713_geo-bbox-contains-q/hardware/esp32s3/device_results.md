# ESP32-S3 device validation — rm_geo_bbox_contains_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated bbox implementation and its `rm_geo_lon_wrap_q` dependency were compiled and uploaded together. Arduino reports 278,619 bytes program storage and 21,436 bytes global/static RAM. No output pointer or heap is used; the harness returns Boolean membership and per-call cycle count.

## Differential test

Three deterministic runs were compared against an independent Python arbitrary-precision longitude-wrap and interval oracle. Each run checks 91,125 combinations across latitude limits, longitudes around ±180° and full-turn boundaries, valid/inverted latitude bounds and west/east seam combinations, followed by 25,000 seeded full-int32 six-tuples. Invalid latitude inputs and south>north must return false; crossing boxes use the wrapped disjunction rule.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3713c0de | 116,125 | 0 | 69.93 | 2,481 |
| 0x3713c0df | 116,125 | 0 | 70.04 | 3,151 |
| 0x3713c0e0 | 116,125 | 0 | 70.27 | 2,875 |
| Total | 348,375 | 0 | — | 3,151 |

Mean latency was 0.291–0.293 microseconds at 240 MHz. Maximum observed is not a WCET guarantee. The device results include the three longitude wrap calls and confirm inclusive edges, antimeridian crossing and invalid-latitude rejection.

## Embedded use

Useful for rectangular geofences and waypoint bounds in fixed-point GNSS firmware when boxes may cross the antimeridian. It is allocation-free and avoids floating point, but its coordinates are Q16.16 degrees and its bounds are rectangular in latitude/longitude space, not geodesic. For already-normalized longitude values, direct comparisons are cheaper; use polygon/geodesic geometry for irregular regions and do not use wrapping to conceal invalid latitude data.
