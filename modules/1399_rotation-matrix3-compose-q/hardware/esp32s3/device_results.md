# ESP32-S3 validation: `rm_rotation_matrix3_compose_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU set to 240 MHz.
- Toolchain: Arduino CLI 1.4.1, ESP32 core 3.3.10; production compose routine and checked signed addition.
- Harness footprint: 278,987 bytes flash; 21,436 bytes globals.
- Each run streamed 20,001 matrix pairs: one directed full-width overflow case, 15,000 seeded arbitrary full-width pairs, and 5,000 independently generated Q1.30 rotation matrix pairs. Output alternated out-of-place, alias-left, and alias-right modes.
- Independent Python arbitrary-precision oracle modeled each sequential int64 partial sum, nearest-even Q30 division, and int32 output range. Rejected compositions had to preserve the selected aliased matrix or output sentinel.

## Results

| Run | Pairs | Expected rejects | Mismatches | Mean time/all cases | Rotation mean time | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|
| 1 | 20,001 | 14,488 | 0 | 3.9715 us | 8.2123 us | 5,619 cycles |
| 2 | 20,001 | 14,488 | 0 | 3.9773 us | 8.2226 us | 4,574 cycles |
| 3 | 20,001 | 14,488 | 0 | 3.9628 us | 8.2365 us | 4,607 cycles |

All 60,003 outcomes matched exactly. All 5,000 generated rotation pairs per run succeeded, including left/right alias cases. Arbitrary full-width pairs include expected overflow rejects, so the separate rotation-only timing is more representative of normal composition. Observed maxima are not WCET guarantees.

## Host and toolchain checks

- GCC 16.1 strict C99, warnings-as-errors and `-fanalyzer`: C tests and differential driver passed.
- Clang 22 GNU-target strict C99: tests and differential driver passed.
- Host differential: 15,001 arbitrary full-width matrix pairs exactly matched the Python integer oracle and overflow statuses.
- C tests covered identity, non-commuting rotation order, both alias directions, null pointers, nearest-even ties, coefficient overflow, sequential-sum overflow, and failure preservation.
- Arduino/Xtensa compile and upload passed. ASan/UBSan unavailable because MinGW lacks `libasan` and `libubsan`.
- GCC `-O2` host benchmark: 10k compositions 1 ms, 1M sequential two-matrix applies 65 ms, and 1M precomposed applies 33 ms. This illustrates repeated-use amortization on this host; device costs differ.

## Embedded use and cost

Useful when two frame/calibration transforms will be applied repeatedly to many points; composing once halves later matrix applications. On this ESP32-S3, valid generated rotation pairs took about 8.22 us to compose. For a single vector, direct sequential application may be simpler and differs in rounding because it rounds twice. Any Q1.30 matrix inputs are accepted; the operation does not validate orthogonality, and sequential int64 overflow fails even if a later term could cancel it.
