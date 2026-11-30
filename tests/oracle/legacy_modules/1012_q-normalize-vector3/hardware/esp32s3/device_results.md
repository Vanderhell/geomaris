# ESP32-S3 run record: rm_q_normalize_vector3

Date: 2026-11-03
Board: ESP32-S3, MAC `3c:0f:02:d9:76:f0`
Arduino-ESP32 core: 3.3.10
USB transport: USB Serial/JTAG, COM36
CPU: 240 MHz

## Differential runs

Three reset-and-run sessions each passed 136,280 vectors against the 80-digit Python Decimal oracle: 35,937 dense small vectors in `[-16,16]^3`, 343 signed endpoint triples, and 100,000 seeded full-width triples. Each response echoed all three inputs and passed frame checks. Total candidate results: 408,840.

Each run met the <=0.501 Q15-raw component error bound and <0.0001 vector norm error. Zero-vector invalid behavior preserved all three output sentinels. Startup checks passed all 343 endpoint combinations except the expected zero-vector rejection.

## Float32 Q15 comparison

The comparator computes `sqrtf`, scales to Q15, and uses `lrintf` nearest-even conversion. Each device run found 57 violations of the candidate's 0.501 component-error bound in the 136,280-vector set. Maximum float component error was `0.5022609820936704356`.

First device witness: case 38,339, input `(1603103444,1120965371,1933718038)`, float output `(19098,13354,23036)`, maximum component error `0.5018689574940214554`. The comparator's zero-vector invalid result preserved output sentinels.

## Timing

All three runs reported identical cycles. At 240 MHz, the integer candidate averaged 2,865 cycles/query (about 11.94 us); float32 Q15 averaged 478 cycles/query (about 1.99 us), about six times faster. An eight-vector selected set peaked at 38,770 cycles (about 161.5 us) for `(1,1,1)`; this is a selected-input result, not a proven global maximum.

| Run | Integer cycles | Float32 Q15 cycles | Selected max | Input | Failures |
|---|---:|---:|---:|---|---:|
| 1 | 2,865 | 478 | 38,770 | `(1,1,1)` | 0 |
| 2 | 2,865 | 478 | 38,770 | `(1,1,1)` | 0 |
| 3 | 2,865 | 478 | 38,770 | `(1,1,1)` | 0 |

## Footprint

Arduino test firmware: 280,995 B flash (21% of 1,310,720 B app limit), 21,436 B globals (6% of 327,680 B RAM). Xtensa linked symbols: 246 B candidate, 213 B `rm_q_hypot3`, and 215 B `rm_q_div_round_even`, 674 B total. Stack reports: 48 B, 32 B, and 64 B; deepest helper chain approximately 112 B before caller overhead.
