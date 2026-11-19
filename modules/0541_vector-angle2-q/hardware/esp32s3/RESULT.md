# ESP32-S3 device result: `rm_vector_angle2_q`

## Device and build

- Board: ESP32-S3 Dongle v0.2, ESP32-S3 rev 0.2 at 240 MHz, COM36.
- Toolchain: Arduino CLI 1.4.1 with Espressif Arduino core 3.3.10.
- Upload and flash hash verification: PASS.
- Complete test sketch: 313,728 bytes flash (23% of 1,310,720) and 22,192 bytes globals (6% of 327,680). These are harness totals, not isolated primitive footprint.

## Function and category

Returns the unsigned smaller angle between two nonzero signed Q15 2D vectors, encoded as Q0.32 turns in `[0, 1/2]`. Uses widened integer dot/cross products and a fixed-point CORDIC; no heap or floating-point operations are used by the primitive. Null pointers or zero vectors fail without changing the output.

Category: fixed-point geometry / direction comparison. Embedded use includes occasional angle checks between encoder, IMU, motor, or calibration vectors on a target without a useful floating-point unit. It returns no orientation sign and is not a near-zero-vector condition estimator.

## Device checks

- PASS: all 2,304 valid pairs from the seven-value signed-int16 endpoint component set; zero-vector endpoint cases also checked for failure and output preservation.
- PASS: all 82,944 pairs of nonzero vectors from `[-8,8]^2`.
- PASS: 200,000 seeded full-int16 vector pairs checked on the device against the double-precision `atan2` reference with the specified 64-code error bound; input-order symmetry also checked.
- PASS: 1,024 vectors streamed from the board and compared with an independent Python `math.atan2` Q0.32 oracle. The host verifier also regenerated and checked each deterministic input pair.
- PASS: equal, perpendicular, opposite, and zero-vector cases; null output handling.
- Device reported 485,928 checks and `RMDEVICE|DONE`; no timeout or failure.
- Host: `python -m pytest -q tests` => 2 passed. Strict GCC C11 differential harness => PASS, maximum error 12 Q0.32 codes (allowed 64).

## Timing on device

At 240 MHz, three rounds of 5,000 nonzero seeded vector pairs were measured with the ESP32-S3 cycle counter. Each comparison used the same generated inputs:

- Integer CORDIC API: 3,200.45 cycles/call average, about 13.34 µs.
- Double `atan2` plus Q0.32 conversion: 4,551.99 cycles/call average, about 18.97 µs.

On this board and measurement harness, the CORDIC took about 30% fewer cycles than the double-precision `atan2` reference. This does not predict performance on targets with hardware floating point or a CORDIC peripheral. Per-run inputs that happened to be zero were skipped before either measured call.

## Assessment

The device results support the stated bounded error and zero-input behavior for this ESP32-S3 build. Its fixed iteration work and integer-only implementation fit specialized no-FPU geometric calculations when unsigned angle output is directly useful. A dot/cross threshold is cheaper when only a coarse comparison is needed; an FPU or hardware CORDIC can be preferable on other targets. The 31-step CORDIC plus normalization remains costly for hot control-loop paths.

Device verdict: PASS on ESP32-S3 rev 0.2 with this compiler/core configuration. Other boards and compiler configurations remain unmeasured.
