# ESP32-S3 result: rm_affine2_inverse_q

## Disposition and purpose

**SPECIALIZED.** Inverts a signed fixed-point 2×2 matrix at the same Q scale, using exact rational nearest-even rounding and rejecting singular/out-of-range results. Kept isolated from the public API.

## Contract exercised

For row-major raw matrix `A=[[a,b],[c,d]]` and fractional bits `f∈[0,31]`, determinant `D=a*d-b*c` must be nonzero. Each inverse raw coefficient is `RNE(adj(A)[i] * 2^(2f) / D)` and must fit int32. Determinant arithmetic is checked, rounding is exact ties-to-even, and the complete output matrix is stored only after all four coefficients succeed. Null input/output and `f>31` fail. Input/output aliasing is supported by copying input first.

## ESP32-S3 validation

- RoundMath ESP32-S3 Dongle v0.2 on COM36, 240 MHz Xtensa LX7; compiled/flashed with Arduino ESP32 core 3.3.10 and checked-subtract dependency.
- 3,125 exhaustive matrices over coefficients -2..2 at fractional bits 0, 1, 4, 16, and 31; 49 endpoint diagonal cases; 4,096 bounded random matrices; and 4,096 full-width random matrices: 11,366 device requests individually matched independent Python `Fraction` nearest-even oracle.
- Singular matrices, exact identity, determinant sign/range, zero coefficients, output preservation on failure, null and invalid fractional bits were covered; host tests checked input/output aliasing. Firmware reported zero failures.
- Identity inverse averaged 26,939 cycles/call (~112.25 us at 240 MHz). The bit-at-a-time 128/64 division is the dominant cost; this is a board average, not WCET.
- Complete firmware image 310,496 B flash (23% of 1,310,720 B); globals 22,184 B (6% of 327,680 B); free heap after run 352,636 B. Includes Arduino harness.

## Host and footprint evidence

- Candidate pytest suite: 2 passed.
- Host GCC C11 `-O2 -Wall -Wextra -Wconversion -Werror` smoke passed identity, singular rejection with transactional preservation, and input/output aliasing.
- Xtensa GCC `-Os`: inverse `.text` 585 B plus checked-subtract `.text` 86 B; `.data`/`.bss` zero. Stack reports 160 B for inverse and 32 B for checked subtraction (192 B nested frames). No heap/table.
- Clang-cl host unavailable because MSVC standard-library headers are absent; target built with Xtensa GCC.

## Embedded usefulness and alternatives

**Useful when:** infrequent calibration/setup needs to invert a fixed-point 2×2 transform on an MCU without floating point, and exact rational rounding plus explicit singular/overflow rejection matter more than runtime cost.

**Not useful when:** inversion occurs in a high-rate control loop, matrix is singular/ill-conditioned or results frequently exceed int32, or a platform FPU/library can perform this work more efficiently. The measured ~112 us and ~192 B nested stack make this poor for tight interrupt paths. Precompute the inverse offline or use a specialized orthogonal/scale transform where valid.

## Redundancy analysis and limitations

This is not equivalent to affine composition/application: it computes an inverse with exact rational rounding. Its domain is narrow (2×2 Q matrices), and a local high-precision or offline inverse may be preferable. It intentionally rejects zero determinant and any inverse coefficient outside int32. Rounding means applying the inverse is approximate; it does not prove a round-trip identity, condition-number bound, or numerical stability for nearly singular matrices. Keep specialized and off the general public API until a concrete runtime use justifies the cost.
