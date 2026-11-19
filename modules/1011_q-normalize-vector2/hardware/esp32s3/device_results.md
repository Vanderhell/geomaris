# ESP32-S3 run record: rm_q_normalize_vector2

Date: 2026-11-03
Board: ESP32-S3, MAC `3c:0f:02:d9:76:f0`
Arduino-ESP32 core: 3.3.10
USB transport: USB Serial/JTAG, COM36
CPU: 240 MHz

## Device differential runs

Three separate USB Serial/JTAG reset-and-run sessions passed the candidate against the 80-digit Python Decimal oracle. Each run checked 165,585 vector cases: 65,536 exhaustive int8 pairs, 49 signed endpoint pairs, and 100,000 seeded full-width pairs. Each response echoed both input components and was checked for framing. Total candidate results checked: 496,755.

Each run passed the candidate's 0.501-Q15-raw component error bound and 0.0001 vector norm error bound. The zero vector was rejected transactionally with both output sentinels preserved. Device startup boundary checks passed all 49 signed endpoint pairs.

## Float32 Q15 comparison

The comparator computes `sqrtf`, scales to Q15, and rounds with `lrintf` (nearest-even). On the same vectors, each ESP32-S3 run found 31 of 165,585 results outside the 0.501 candidate error bound. Maximum float component error was `0.5021272141315189386`. First witness: case 65,844, input `(1478459921, 607855673)`, float result `(30306,12460)`, maximum component error `0.5012710580070196449`. The float comparator's zero-vector invalid result also preserved output sentinels.

## Timing

All three runs reported identical cycle measurements. The candidate averaged 2,381 cycles/query (about 9.92 us); the float32 Q15 comparator averaged 357 cycles/query (about 1.49 us), about 6.7 times faster. Candidate timing covered a precomputed 16-vector full-range sequence and included array lookup/output accumulation. The maximum over eight selected vectors was 37,366 cycles (about 155.7 us) at `(1,0)`; this is a selected-input result, not a domain-wide worst-case proof.

| Run | Candidate cycles | Float32 Q15 cycles | Selected max | Input | Failures |
|---|---:|---:|---:|---|---:|
| 1 | 2,381 | 357 | 37,366 | `(1,0)` | 0 |
| 2 | 2,381 | 357 | 37,366 | `(1,0)` | 0 |
| 3 | 2,381 | 357 | 37,366 | `(1,0)` | 0 |

## Footprint

Arduino test firmware: 280,455 B flash (21% of 1,310,720 B app limit), 21,436 B globals (6% of 327,680 B RAM). Candidate and helper symbols in the Xtensa link: 161 B `rm_q_normalize_vector2_experiment`, 197 B `rm_q_hypot2`, and 215 B `rm_q_div_round_even`, 573 B total. Stack reports: 48 B, 32 B, and 64 B; deepest helper chain approximately 112 B before caller overhead.
