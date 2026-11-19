# ESP32-S3 result: rm_along_track_progress_q

## Status and purpose

**SPECIALIZED**, retained as an isolated experiment. Computes signed progress of point P along the directed infinite line A?B, measured from A.

**Category:** fixed-point navigation / waypoint progress and overshoot.

## Contract exercised

For `d=B-A`, `q=P-A`, and `n=dx?+dy?`, return `sign(dot(d,q))*RNE(|dot(d,q)|/sqrt(n))` as signed int32 raw Q15. Positive means forward along A?B. The bounded integer search locates the exact floor and compares exact squared values for nearest-even rounding. Null output or a degenerate line returns false and preserves output.

## Device and test evidence

- RoundMath ESP32-S3 Dongle v0.2, COM36, Xtensa LX7 at 240 MHz; Arduino ESP32 core 3.3.10; final firmware compiled and flashed.
- **21,960** device outputs exactly matched the independent Python arbitrary-precision integer oracle: 6,561 reduced-domain B/P combinations with A=(0,0); 7,203 selected int16 endpoint combinations; four explicit degenerate/behind/beyond/cardinal fixtures; and 8,192 deterministic full-Q15 random tuples (seed `0x828C157`).
- Startup null-output and degenerate-line checks passed; degenerate failure preserved the sentinel. Device stream completed without timeout or mismatch.
- Candidate pytest suite: **3 passed**, including 6,561 reduced-domain cases, 7,203 edge cases, 200,000 seeded Q15 tuples, and explicit forward/reverse and behind/beyond behavior. Additional strict GCC smoke passed signed projection, overshoot, degenerate rejection, and null output.
- Stateless; cumulative long-run behavior is not applicable.

## Measured cost

- ESP32-S3 average: **1,237 cycles/call**, about **5.15 ?s at 240 MHz**, measured over 10,000 calls. The algorithm has a fixed 17-step integer search; this average is not a formal WCET guarantee.
- Xtensa GCC `-Os`: `.text` 420 B; `.data`/`.bss` 0 B; stack frames are 96 B for the API and 48 B for the multiplication helper, approximately 144 B at deepest nesting. No heap, lookup table, or mutable globals.
- Complete Arduino image: 310,352 B flash; globals 22,184 B; 352,636 B free heap at startup. Totals include the Arduino runtime and serial harness.
- Host experiment benchmark: 1M integer calls 0.139 s versus 0.003 s for double square-root/division expressions on its x86-64 FPU host. This does not predict MCU floating-point cost; the direct board timing is reported above.

## Compiler and sanitizer validation

- Xtensa ESP32-S3 GCC 14.2 strict C99 `-Os -Wall -Wextra -Wconversion -Werror`: PASS.
- Host GCC differential suite and strict smoke: PASS; candidate-selected Clang compile/runtime checks: PASS.
- ASan/UBSan libraries were unavailable in MinGW; MSVC runtime and sanitizers were not run. No PASS is claimed for those.

## Embedded usefulness

**Useful when:** integer-only Q15 path following, low-rate waypoint guidance, or overshoot diagnostics need a signed along-track signal; pairing it with `rm_cross_track_error_q` gives longitudinal and lateral components relative to the same infinite line. About 5.15 ?s average may fit moderate-rate guidance outside a tight interrupt path.

**Not useful when:** an FPU and approximate floating-point projection are acceptable; the application needs progress clamped to a finite segment (caller must separately clamp); arbitrary Q formats are required; only radial proximity is needed (`rm_waypoint_distance2_i32`); or the target cannot spend ~144 B stack and the measured cycles.

## Alternatives, redundancy, and limitations

`rm_cross_track_error_q` yields the orthogonal error, not along-track progress. The two are independent components of point-vs-line geometry, so this is not redundant with the previous candidate. Floating-point dot/length projection is a simpler option on suitable targets. The input is restricted to signed int16 Q15 and the line is infinite, not segment-clamped. Exact integer arithmetic is predictable but relatively costly.
