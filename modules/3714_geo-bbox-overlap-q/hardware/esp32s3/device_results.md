# ESP32-S3 device validation — rm_geo_bbox_overlap_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

Compiled and uploaded the isolated overlap implementation together with its longitude-wrap dependency. Arduino reports 278,723 bytes program storage and 21,436 bytes global/static RAM. The harness measures the full call, including validation, four longitude normalizations, and segment comparisons.

## Differential test

Three deterministic runs were compared with an independent Python big-integer oracle that validates latitude intervals, normalizes longitude, splits antimeridian-crossing intervals, and compares inclusive segment intersections. Each run covers 512 directed boundary/seam combinations plus 30,000 seeded full-int32 eight-tuples. The random set mixes valid latitude intervals with invalid latitude and inverted bounds; longitude inputs span the full int32 domain.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3714c0de | 30,512 | 0 | 249.13 | 2,598 |
| 0x3714c0df | 30,512 | 0 | 261.51 | 2,435 |
| 0x3714c0e0 | 30,512 | 0 | 265.63 | 3,043 |
| Total | 91,536 | 0 | — | 3,043 |

Mean latency was 1.038–1.107 microseconds at 240 MHz. The maximum observed is not a WCET bound. Results include invalid-bound rejection, inclusive touching edges, wrap crossings, and both longitude segment splits.

## Embedded use

Useful for Q16.16 geofences or map rectangles that must test region intersection across the antimeridian. It is stateless and allocation-free, but has higher code/stack cost than simple rectangular comparisons and performs several modulo wraps. Prefer pre-normalizing bounds or direct segment comparisons when a fixed set of regions is reused; use polygon/geodesic geometry for irregular regions. Latitude/longitude boxes are not metric-distance boxes.
