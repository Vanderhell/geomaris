# ESP32-S3 device results

- Primitive: `rm_approx_split_point_u32` (SPECIALIZED), chooses the lowest interior sample index minimizing the maximum exact sampled linear-interpolation error across two endpoint-anchored segments.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 279,023 bytes flash and 22,460 bytes globals; fixed sample buffer holds 256 int32 values.
- Three runs checked 3,376 curves each (10,128 total), with exact agreement against an independent Python `Fraction` oracle. Coverage exhaustively enumerated every sequence over {-1,0,1} for lengths 3..7, included constant/linear/nonlinear and int32-extreme curves, 100 seeded full-width curves up to 256 samples/run, invalid counts, and null pointers. Lowest-index tie resolution matched.
- Mean latency across this mixed workload: 187.42906, 187.39966, and 187.37817 us/call. Maximum observed: 4,087,286, 4,087,295, and 4,087,305 cycles (about 17.0 ms) for the largest curves. These are observed timings, not WCET guarantees; the search is quadratic in sample count.
- Compile, flash verification, and device comparisons passed.
- Useful for one-time compression or simplification of small calibration curves where selecting one breakpoint by minimax sampled error is meaningful. Not suitable for large curves or frequent real-time updates; a bounded offline optimizer or preselected knots are better. The contract optimizes only sample-point error, not between-sample behavior or a global continuous minimax fit.
# ESP32-S3 device validation: rm_approx_split_point_u32

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Isolated firmware: 279,055 bytes flash image, 22,460 bytes static RAM.

The selected split is the lowest interior index minimizing the maximum of two exact normalized sampled absolute errors, with uniformly spaced samples. Independent Python `Fraction` oracle exhaustively evaluated every candidate split and both segment errors. Three runs × 1,279 arrays covered every count 3–256 with flat, linear, quadratic and impulse patterns, invalid counts, null arrays/output, and 256 seeded random arrays per run.

| Run | Arrays | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 1,279 | 0 | 1,320,498.68 | 4,288,374 |
| 2 | 1,279 | 0 | 1,320,513.40 | 4,288,352 |
| 3 | 1,279 | 0 | 1,320,506.87 | 4,288,294 |

All 3,837 outputs matched, including lowest-index tie choice. The maximum observed 4.288M cycles is about 17.9 ms at 240 MHz; not a WCET proof. The quadratic search has O(count^2) work and is appropriate only for offline/small table fitting, not an embedded control loop. SPECIALIZED due to that narrow role and high worst-size cost.
