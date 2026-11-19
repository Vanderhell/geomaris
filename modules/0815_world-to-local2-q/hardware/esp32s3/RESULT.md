# ESP32-S3 result: rm_world_to_local2_q

## Status and purpose

**SPECIALIZED.** This exact direct solver converts a world-space point into local coordinates for an affine transform. It avoids first rounding a separately computed inverse matrix.

**Category:** fixed-point geometry / coordinate transforms.

## Contract exercised

For `M=[[a,b],[c,d]]`, translation `t`, world point `w`, and `f?[0,31]`, let `dx=w.x-t.x`, `dy=w.y-t.y`, and `D=a*d-b*c`. The outputs are exact rational nearest-even roundings of `2^f*(d*dx-b*dy)/D` and `2^f*(-c*dx+a*dy)/D`. Singular matrices, invalid pointers, `f>31`, determinant/numerator failure, or outputs outside int32 return false and preserve both outputs. No saturation. Inputs are copied before writes, supporting output aliasing.

## Device and test evidence

- RoundMath ESP32-S3 Dongle v0.2, COM36, Xtensa LX7 at 240 MHz; Arduino ESP32 core 3.3.10; compile and flash succeeded.
- **22,954** binary request/response cases matched the independent Python `Fraction` oracle individually: all 14,641 matrices in `[-5,5]^4` at `f=3` for a fixed nonzero displacement; 49 int32 diagonal endpoint cases; 64 constructed singular matrices; 8 near-singular/tie fixtures; 4,096 bounded deterministic random cases; and 4,096 full-width deterministic random cases. Seed `0x815A21`.
- Device startup null-input, invalid-fractional-bit, and singular-matrix checks passed with output sentinels preserved. The full stream completed without timeout or mismatch. Host tests additionally exercised output aliasing.
- Existing candidate pytest suite: **2 passed**. Its actual checked-call count is 103,068 including the alias call (not 114,695 as the original candidate result document stated). The suite includes 100,000 seeded full-width oracle comparisons.
- Stateless conversion; cumulative-error long-run testing does not apply. Consecutive device requests exercised transport and deterministic repeatability.

## Measured cost

- Identity transform average: **13,510 cycles/call**, about **56.3 ?s at 240 MHz**, measured over 1,000 device calls. This is an average, not a worst-case timing bound; determinants and operands influence the division path only through fixed 128-bit loops and validation.
- Xtensa GCC `-Os`: primitive `.text` 826 B plus checked-subtract dependency 86 B; `.data` and `.bss` zero. Reported stack frames: 112 B for the public function, 64 B for coordinate solver, and 32 B for checked-subtract. Maximum nested path through solver is about 176 B; checked subtraction returns before coordinate solving.
- Complete Arduino image: 311,120 B flash; globals 22,184 B; 352,636 B free heap at startup. Firmware totals include runtime and serial harness.
- No heap, lookup tables, or mutable global state. Two exact bounded wide divisions dominate runtime.

## Compiler and sanitizer validation

- Xtensa ESP32-S3 GCC 14.2 `-Os -Wall -Wextra -Wconversion -Werror`: PASS.
- Host GCC C11 `-O2 -Wall -Wextra -Wconversion -Werror` smoke: PASS (identity, alias, invalid f, singular rejection, and output preservation).
- Candidate pytest differential suite: PASS.
- Clang runtime/sanitizers were unavailable because installed Clang cannot locate C standard headers (`assert.h`). MSVC runtime and ASan/UBSan were not run; no PASS is claimed for them.

## Embedded usefulness

**Useful when:** an integer-only embedded device converts one or a few points back into a calibration frame and needs a single final exact-rational rounding rather than rounding an intermediate inverse. This can suit camera calibration, robotics, navigation, or configuration-time geometry when tens of microseconds per point are acceptable.

**Not useful when:** many points share the same transform; precompute an inverse once and apply it. Avoid high-rate control or interrupt paths: 56 ?s average and ~176 B nested stack are material. On FPU targets, a floating-point solve may be clearer or faster. Exact nonsingularity does not imply good conditioning, and this solver does not prevent sensitivity to nearly singular matrices.

## Alternatives, redundancy, and limitations

The result can be composed from `rm_affine2_inverse_q` and `rm_affine2_apply_q`, but that path rounds the inverse first and then rounds applied coordinates. This candidate instead rounds only final coordinates and was retained for that narrow contract. For repeated points the inverse-plus-apply path has lower amortized cost. The implementation rejects singular or unrepresentable results; it does not saturate, assess condition number, or guarantee round-trip recovery.

## Final rationale

The exact one-off solve is a distinct numeric contract with real value when intermediate inverse rounding is unacceptable. Device oracle tests confirm the implementation, but two long divisions, code size, stack use, and measured latency keep it SPECIALIZED rather than general API material.
