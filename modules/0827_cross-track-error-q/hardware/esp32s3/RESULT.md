# ESP32-S3 result: rm_cross_track_error_q

## Status and purpose

**SPECIALIZED**, retained as an isolated experiment. Computes signed perpendicular distance from a Q15 point to a directed infinite line.

**Category:** fixed-point navigation / lateral tracking error.

## Contract exercised

For `d=(bx-ax,by-ay)` and `q=(px-ax,py-ay)`, compute `cross=dx*qy-dy*qx`, `norm2=dx?+dy?`, then return `sign(cross)*RNE(|cross|/sqrt(norm2))` as signed int32 Q15. Positive values mean the point is left of A?B. The 128-bit comparisons find the exact integer floor and exact nearest-even threshold without floating point. Null output or a degenerate line fails and preserves output.

## Device and test evidence

- RoundMath ESP32-S3 Dongle v0.2, COM36, Xtensa LX7 at 240 MHz; Arduino ESP32 core 3.3.10; final firmware compiled, flashed, and tested.
- **21,960** device results matched the independent Python arbitrary-precision integer oracle exactly: 6,561 exhaustive reduced-domain B/P combinations with A=(0,0); 7,203 Q15 edge-coordinate combinations; four degenerate/cardinal/extreme fixtures; and 8,192 deterministic full-Q15 random tuples (seed `0x827C157`).
- Degenerate-line and null-output startup checks passed; failure sentinel remained unchanged. The full serial stream completed without timeout or mismatch.
- Existing candidate pytest suite: **3 passed**, including 6,561 reduced-domain cases, 7,203 edge cases, 200,000 seeded full-Q15 tuples, reversed-line sign symmetry, and selected Clang build/runtime checks. Additional strict GCC host smoke passed sign, degenerate and null-output behavior.
- Stateless; long-run state testing is not applicable.

## Measured cost

- ESP32-S3 average: **1,244 cycles/call**, about **5.18 ?s at 240 MHz**, measured over 10,000 calls. It has a fixed 17-step search with software 64?64-to-128 comparisons; this average is not a formal WCET bound.
- Xtensa GCC `-Os`: `.text` 420 B, `.data`/`.bss` 0 B; stack report is 96 B for the API and 48 B for multiplication helper, approximately 144 B deepest nested stack. No heap, table, or mutable global state.
- Complete Arduino firmware: 310,208 B flash image; globals 22,184 B; 352,636 B free heap at startup. These totals include the Arduino runtime and serial harness.
- Host benchmark in the experiment measured 1M exact integer calls in 0.138 s versus 1M double square-root/division expressions in 0.003 s on an x86-64 FPU host. That comparison is host-specific; the direct MCU measurement is the 1,244-cycle result above.

## Compiler and sanitizer validation

- Xtensa ESP32-S3 GCC 14.2 strict `-Os -Wall -Wextra -Wconversion -Werror`: PASS.
- Host GCC strict differential suite and smoke: PASS; existing candidate Clang compile/runtime selection: PASS.
- Sanitizer runtime libraries are unavailable in the installed MinGW GCC toolchain. MSVC runtime and sanitizers were not run; no PASS is claimed for them.

## Embedded usefulness

**Useful when:** Q15 path-following, low-rate waypoint navigation, or control diagnostics need a signed metric cross-track error with exact deterministic nearest-even rounding. The measured ~5.2 ?s average may suit moderate-rate telemetry/control outside a tight ISR budget.

**Not useful when:** only left/right orientation is needed (`rm_line_side_i32` is much cheaper); distance to a finite segment is needed (this is an infinite line); coordinates use arbitrary Q formats; a high-rate loop cannot afford software wide multiplies; or an FPU makes a floating-point cross-product and norm acceptable and faster. The narrow int16 coordinate scale limits general reuse.

## Alternatives, redundancy, and limitations

`rm_line_side_i32` returns orientation only and does not provide a metric, so this is a distinct contract, not a wrapper duplicate. On FPU targets, use a floating-point cross product divided by line norm. For a segment, clamp the along-track projection and handle endpoint distances separately.

Coordinates are signed int16 Q15 and the line is directed and infinite. The exact software-wide multiplication/comparison is relatively expensive. No MCU-specific WCET or formal geometric error estimate is needed for this exact integer result, but applications must budget the measured cycles and stack. Candidate remains SPECIALIZED because of its focused domain and cost.
