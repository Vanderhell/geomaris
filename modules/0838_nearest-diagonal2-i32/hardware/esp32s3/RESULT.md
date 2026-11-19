# ESP32-S3 result: rm_nearest_diagonal2_i32

## Status and purpose

**SPECIALIZED**, retained in isolation. Selects the nearest of four compass diagonal directions for a signed int32 displacement.

**Category:** discrete grid geometry / isometric movement.

## Contract exercised

Directions are NE, NW, SW, SE encoded 0..3 counter-clockwise. For nonzero `(dx,dy)`, choose the diagonal in the same sign quadrant. On a cardinal axis, two diagonals tie; the contract chooses the next diagonal counter-clockwise. Zero vector and null output fail, preserving a non-null output. No arithmetic beyond sign comparisons is needed, including for `INT32_MIN`.

## Device and test evidence

- RoundMath ESP32-S3 Dongle v0.2, COM36, Xtensa LX7 at 240 MHz; Arduino ESP32 core 3.3.10; compiled and flashed successfully.
- **24,611** device outputs matched the independent Python quadrant/tie oracle: 16,384 exhaustive vectors in `[-64,63]^2`; 25 combinations from int32 endpoints; 10 axis/extreme fixtures including `(-2^31,1)`; and 8,192 seeded full-int32 vectors (seed `0x838C157`).
- Null-output and zero-vector startup checks passed; output sentinel remained 99 on zero-vector failure. No serial mismatch or timeout.
- Candidate pytest suite: **2 passed**, including 100,000 seeded full-range vectors, endpoint and near-axis adversarial cases, and Clang strict compile/runtime vectors. Additional host smoke passed NE/N axis ties, `INT32_MIN`, zero preservation, and null output.
- Stateless; long-run state testing is not applicable.

## Measured cost

- ESP32-S3 average: **39 cycles/call**, about **0.16 ?s at 240 MHz**, measured over 10,000 calls. This fixed sign/quadrant logic is not a WCET analysis.
- Xtensa GCC `-Os`: `.text` 67 B; `.data`/`.bss` 0 B; reported stack 32 B. No heap, table, or mutable state.
- Complete Arduino image: 309,952 B flash; globals 22,184 B; 352,636 B free heap at startup. Firmware totals include Arduino runtime and serial harness.

## Compiler and sanitizer validation

- Xtensa ESP32-S3 GCC 14.2 strict C99 `-Os -Wall -Wextra -Wconversion -Werror`: PASS.
- Host GCC candidate suite and smoke: PASS; candidate Clang strict compile/runtime vectors: PASS.
- Sanitizers and MSVC runtime were not run in this device lifecycle; no PASS is claimed.

## Embedded usefulness

**Useful when:** an isometric grid, diagonal-only movement mode, or four-way diagonal actuator needs a tiny explicit direction code and a defined cardinal tie rule. The measured ~39 cycles is negligible for typical MCU control logic.

**Not useful when:** cardinal and diagonal directions must all compete (`rm_grid_direction8_i32` does that); continuous heading is needed (`rm_bearing2_q`); or the only consumer needs one local sign/quadrant branch, in which case inline comparisons are simpler and avoid a helper API.

## Alternatives, redundancy, and limitations

The operation is exactly sign/quadrant selection with a specified axis tie policy. It is mathematically distinct from nearest-of-eight: for example, `(-2^31,1)` chooses NW here, while eight-sector quantization selects W. `rm_grid_direction8_i32` is the broader contract but does not preserve the chosen diagonal near cardinal axes. Because local sign checks can trivially reproduce this behavior and the use case is narrow, retain as SPECIALIZED instead of expanding general API. Output ordering and axis ties must be observed by callers.
