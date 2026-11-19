# ESP32-S3 device results

- Primitive: `rm_approx_segment_slope_q` (SPECIALIZED), computes the signed segment slope in Q(f) with nearest/ties-to-even rounding.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,675 bytes flash and 21,436 bytes globals.
- Three runs checked 50,603 tuples each (151,809 total), with exact agreement against a Python signed rational half-even oracle. Coverage included negative/positive dx and dy combinations across f=0,1,2,8,16,31; exact half ties, zero dx, f=32, extreme int32 endpoints, representable/unrepresentable slopes, 50,000 seeded full-width segments/run, and null output. Failures preserved the sentinel.
- Mean latency: 1.51547, 1.46787, and 1.50238 us. Maximum observed: 4,217, 4,691, and 4,656 cycles; maxima may include interrupts and are not WCET guarantees.
- Compile, flash verification, and device differential checks passed. Runtime includes widened signed differences, 64-bit division, and nearest-even rounding.
- Useful for fixed-point line interpolation and calibration segments when slope is reused. For a single line evaluation, computing the ratio locally or using a cross-product form may be cheaper; floating-point geometry may be simpler if deterministic Q-format output is not required. Vertical segments are rejected because their slope is undefined.
# ESP32-S3 device validation: rm_approx_segment_slope_q

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Isolated SPECIALIZED firmware: 278,715 bytes flash image, 21,436 bytes static RAM.

Computes `(y1-y0)/(x1-x0) * 2^fractional_bits` with nearest-even rounding, rejecting zero dx, f>31 and results outside int32. Independent Python arbitrary-precision rational oracle tested coordinate extrema and reversal, zero/horizontal/vertical cases, all F boundaries, exact half-code ties with both quotient parities and signs where representable, overflow rejection and sentinel preservation, plus 100,000 seeded endpoint tuples per run.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 100,649 | 0 | 298.34 | 3,908 |
| 2 | 100,649 | 0 | 301.09 | 4,350 |
| 3 | 100,649 | 0 | 297.42 | 4,192 |

All 301,947 calls matched. Mean 1.239–1.254 us at 240 MHz. Max observed values are not WCET. Stateless. SPECIALIZED for fixed-point segment/LUT slope generation where Q scaling and nearest-even are required; floating point or wider intermediate APIs may be clearer when available.
