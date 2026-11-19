# ESP32-S3 validation: `rm_angle_distance_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; firmware invokes the isolated candidate C implementation.
- Harness footprint: 280,519 bytes flash; 21,508 bytes globals.
- Three repeated board runs matched Python arbitrary-integer oracle digests; firmware also counted any output outside `[0,205887]`.

## Results

| Workload per execution | Calls | Range violations | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|---:|
| Exhaustive ordered pairs from `[-128,127]²` | 65,536 | 0 | 122.14 | 0.5089 us | 1,365 cycles |
| All 411,775 residues + 289 extreme/period pairs + 100,000 seeded full-width pairs | 512,064 | 0 | 126.60 | 0.5275 us | 1,399 cycles |

All 1,732,800 board outputs matched over three runs. Stable hashes were `0xF21E1BC5` and `0x714FA13F`; the measured output range had zero violations. Full-width workload means stayed between 126.49 and 126.60 cycles (0.5270–0.5275 us). Timing includes call and cycle-counter overhead; observed maxima are not WCET guarantees. The function is stateless.

## Embedded use and cost

Useful for angular error magnitudes in heading thresholds, diagnostics, motor control, and sensor fusion when input angles can be arbitrary signed Q16.16 codes. It takes about 0.51–0.53 us on a 240 MHz ESP32-S3. If only a signed delta is needed, use a signed wrap helper; if the application already uses unsigned phase, use that representation directly. The result is exact on the project's discrete 411775-code ring, not on unquantized real radians.

## Verification

GCC strict C99/analyzer properties, 200,324 exact Python differential values, all 65,536 exhaustive small pairs, all 411,775 residues, Clang-CL `/W4 /WX`, Arduino/Xtensa build/upload, and all 1,732,800 board/oracle results passed. ASan/UBSan are unavailable in the MinGW toolchain, as recorded in the candidate result.
