# rm_matrix2_solve_q ? ESP32-S3

## Device and build

- ESP32-S3 Dongle v0.2 at 240 MHz, COM36; Arduino ESP32 core 3.3.10.
- Sketch: 311,916 bytes flash (23% of 1,310,720); globals 22,184 bytes (6% of 327,680). Upload and flash verification passed.

## Function and embedded category

Solves a 2?2 linear system whose matrix and right-hand-side raw inputs are signed Q15. Cramer numerators are divided by the determinant and rounded to nearest-even; singular, invalid-domain, or int32-overflow results fail without changing either output. Category: small normalized 2D calibration, control or sensor transforms. Stateless; uses bounded int64 arithmetic and two 64-bit rational divisions.

## Device evidence

- 1,115,634 checks passed: all 15,625 combinations of six values from `[-2,2]`; Q15 endpoint, singular, near-singular and output-boundary cases; invalid domain and pointer/output alias cases; 100,000 seeded random systems; and one million additional systems.
- Independent Python `Fraction` oracle matched 1,024 streamed full-Q15 matrices and RHS rows from the device, including exact nearest-even quotient and output validity. The streamed rows happened to be valid; singular/overflow rejection was separately exercised and fuzzed on-device.
- Five runs of 50,000 well-conditioned systems at 240 MHz averaged 786.40 cycles/call (about 3.28 ?s). This includes input generation and the checked solve. No comparable embedded solver exists in the project; no synthetic baseline is presented.
- Three pytest tests and strict GCC C11 candidate test passed. Sanitizers not run on device.

## Use and limits

Useful for selected small normalized systems where inputs fit signed Q15, deterministic exact rounding and atomic checked outputs matter. It does not estimate conditioning: a nonsingular near-zero determinant can produce a very sensitive solution. The narrow Q15 input range, two software 64-bit divisions, and measured cycle cost make it a poor general-purpose solver for tight loops. Wider dynamic range or condition handling calls for a target-specific solver or floating point where appropriate.

## Result

ESP32-S3 boundary, exhaustive small-domain, random and million-call tests passed; all 1,024 board results matched exact Python `Fraction` arithmetic. Runtime and input constraints confirm a narrow embedded use case. **SPECIALIZED**, retained in research and not integrated into public API.
