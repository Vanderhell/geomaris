# ESP32-S3 device validation — rm_annulus_contains_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

Compiled and uploaded the isolated implementation. Arduino reports 278,479 bytes program storage and 21,436 bytes global/static RAM. This predicate has no pointer outputs; the binary harness records one Boolean result and cycle count per test vector.

## Differential test

Three deterministic runs were checked against the independent Python arbitrary-precision squared-distance oracle. Each run covers x/y coordinates -64..64 at center zero for five radius bands, directed int16 extrema and exact-boundary cases, then 50,000 seeded full-domain coordinate/radius tuples. This includes the invalid inner-radius-greater-than-outer-radius contract.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3686c0de | 133,213 | 0 | 60.83 | 4,443 |
| 0x3686c0df | 133,213 | 0 | 60.70 | 4,172 |
| 0x3686c0e0 | 133,213 | 0 | 61.48 | 4,161 |
| Total | 399,639 | 0 | — | 4,443 |

Mean latency was 0.253–0.256 microseconds at 240 MHz. Maximum observed is not a WCET bound. All inclusivity and full-domain random checks matched exactly; no square root or floating-point operation is involved.

## Embedded use

Useful for fixed-point radial zones in touch interfaces, proximity sensors, and control loops where inclusive inner/outer boundaries matter and a square root is unnecessary. The int16 Q8.8 domain has provably safe widened squares and sums. Use a direct squared-distance expression for a one-off check; use floating point or a wider-coordinate implementation if sensor coordinates exceed this domain or downstream code needs actual distance. Quantization error is not modeled.
