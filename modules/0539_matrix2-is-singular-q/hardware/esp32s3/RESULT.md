# ESP32-S3 device result: `rm_matrix2_is_singular_q`

## Device and build

- Board: ESP32-S3 Dongle v0.2, ESP32-S3 rev 0.2, 240 MHz; USB serial/JTAG on COM36.
- Toolchain: Arduino CLI 1.4.1, Espressif Arduino core 3.3.10.
- Upload completed and flash hash verification passed.
- Sketch flash image: 310,936 bytes (23% of 1,310,720); sketch globals: 22,184 bytes (6% of 327,680). These are complete harness figures, not an isolated API delta.
- The board-local C source and header were compared with production `src/` and `include/`; they match.

## What it does and category

Exact integer-matrix predicate: for row-major `[[a,b],[c,d]]`, reports singular iff `a*d == b*c`. It accepts all int32 entries, uses two widened int64 products, and has no scaling, rounding, or tolerance. The API returns false for null pointers and leaves the result unchanged on failure.

Category: fixed-width matrix algebra / exact singularity guard. Embedded uses include checking a fixed-point 2x2 calibration or coordinate transform before a caller attempts inversion. This predicate detects exact singularity only; it does not estimate near-singularity or account for measurement noise.

## Device test results

- PASS: 6,561 combinations from nine signed endpoint values.
- PASS: exhaustive `[-8,8]^4`, 83,521 matrices.
- PASS: 500,000 seeded full-int32 matrices checked against the device-side widened-product predicate.
- PASS: 100,000 generated rank-one matrices all reported singular.
- PASS: one million additional deterministic full-int32 checks.
- PASS: null matrix and null output behavior, including unchanged output on null matrix.
- PASS: 1,024 full-width input rows returned over serial and independently checked by Python arbitrary-precision multiplication/equality; all operands and answers matched the deterministic xorshift stream.
- Device reported 1,690,086 checks, then `RMDEVICE|DONE`; no failure or timeout.
- Host harness: `python -m pytest -q tests` => 2 passed. Strict GCC C11 production regression executable => PASS.

## Timing on device

Five rounds of 100,000 calls were measured with the ESP32-S3 cycle counter at 240 MHz, using the same seeded input generator and volatile result sink in both paths:

- API call: 364.77 cycles/call average, about 1.52 µs.
- Direct two-product equality expression: 306.51 cycles/call average, about 1.28 µs.

The API path measured about 58.26 cycles (19.0%) slower in this harness. This is a small absolute cost for the reusable null-checked contract, though callers with a proven-valid pointer and an already available determinant calculation may prefer direct composition.

## Assessment

The board confirms correct behavior across signed extrema and long deterministic workloads on the intended 32-bit MCU, including cross-checks against Python's unbounded integers. The fixed operation count and tiny state footprint suit calibration and transform validation. It is not useful when an application needs a tolerance-based condition check, when it already computes a safe determinant, or when a floating-point matrix library already owns the inversion contract.

Device verdict: PASS for this board and compiler configuration. This is one hardware target; no portability claim is made for other MCU/compiler combinations.
