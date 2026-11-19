# ESP32-S3 device results

- Primitive: `rm_lens_radial_r2_q` (SPECIALIZED), computes exact raw Q2.60 `x²+y²` for normalized signed Q1.30 coordinates in [-1,+1].
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,447 bytes flash and 21,436 bytes globals.
- Three runs checked 66,705 coordinate/output-pointer pairs each (200,115 total), with exact Python integer-square agreement. Coverage included an exhaustive 129×129 small signed grid, Q1.30 endpoints and neighbors, 50,000 seeded in-domain pairs/run, explicit out-of-domain/int32 extremes, and null outputs. Invalid calls preserved the uint64 sentinel.
- Mean latency: 0.20735, 0.21154, and 0.21643 us. Maximum observed: 3,851, 4,354, and 4,354 cycles; maxima may include interrupt/scheduling outliers and are not WCET guarantees.
- Compile, flash verification, and device differential checks passed. No floating point is used; each result is the exact sum of two widened integer squares.
- Useful as an input stage for radial lens-distortion polynomials and normalized camera-coordinate models. Not useful outside normalized [-1,+1] coordinates; callers with a wider field of view need a wider contract. If downstream code immediately uses floating-point distortion, computing r² in float may be simpler.
