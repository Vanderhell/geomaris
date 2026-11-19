# ESP32-S3 result: rm_affine2_compose_q

## Disposition and purpose

**SPECIALIZED.** Composes outer and inner 2D fixed-point affine transforms so the chain `outer(inner(point))` can be precomputed. It remains isolated from the public API.

## Contract exercised

For `A=(M_a,t_a)` and `B=(M_b,t_b)`, return `M_a*M_b` and `M_a*t_b+t_a` in the same Q format. Every two-product sum is rounded once, ties-to-even, after exact product accumulation. The outer translation is added after rounding. Fractional bits must be 0..31. Any invalid pointer, output overlap, int64 accumulation overflow, or int32 result overflow fails with all outputs unchanged. Inputs are copied first, so output may alias inputs.

## ESP32-S3 validation

- RoundMath ESP32-S3 Dongle v0.2 on COM36, 240 MHz Xtensa LX7; compiled/flashed with Arduino ESP32 core 3.3.10 and `rm_checked_add_i64` dependency.
- 192 RNE-focused vectors across fractional bits 0..31, seven boundary coefficient cases, 4,096 bounded random transforms, and 4,096 full-width transforms: 8,391 binary requests individually matched independent Python arbitrary-integer RNE composition oracle.
- Output matrix and translation were compared for every result; failed compositions preserved sentinels in all six outputs. On-device null/fractional validation passed; host tests check identity/translation order and transactional overflow.
- Identity composition averaged 1,126 cycles/call (~4.69 us at 240 MHz); not a WCET guarantee.
- Firmware image 310,792 B flash (23% of 1,310,720 B); globals 22,184 B (6% of 327,680 B); free heap after test 352,636 B. Harness included.

## Host and footprint evidence

- Candidate pytest suite: 2 passed.
- Host GCC C11 `-O2 -Wall -Wextra -Wconversion -Werror` smoke passed identity, translation order, and failure atomicity.
- Xtensa GCC `-Os`: compose `.text` 475 B plus checked-add `.text` 96 B; `.data`/`.bss` zero. Compiler stack reports: compose 144 B, dot helper 64 B, checked-add callee 32 B; conservative deepest nested frames total 240 B. No heap or tables.
- Clang-cl host validation unavailable due missing MSVC standard headers; target compiled with Xtensa GCC.

## Embedded usefulness and alternatives

**Useful when:** a fixed chain of calibration transforms, camera/robot coordinate transforms, or sensor frames can be composed once so runtime point application needs only one affine transform. The exact one-round-per-dot contract helps keep composition deterministic.

**Not useful when:** transforms change every sample, only one application is needed, or coefficients approach int32 bounds and composition frequently rejects. Composition costs more time/stack and can round differently from sequential application because each composed coefficient is rounded once; applications requiring bitwise equivalence to sequential transforms must account for that semantic change. A float matrix library may suit FPU targets.

## Redundancy analysis and limitations

This is a setup-time matrix/translation composition, distinct from `rm_affine2_apply_q` which applies a transform to a point. It is useful for repeated transforms but specialized because Q scaling, rounding and overflow policy matter. It can fail where sequential transforms might individually succeed, and output coefficients are rounded. It does not report error bounds for accumulated approximation or preserve exact rational composition.
