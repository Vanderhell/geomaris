# ESP32-S3 device results

- Primitive: `rm_vector_lerp_norm2_q` (SPECIALIZED), 2D Q15 normalized linear interpolation (nlerp) with Q0.16 parameter.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 279,127 bytes flash and 21,436 bytes globals.
- Three runs each checked 30,036 cases (90,108 total) against an independent exact integer/Fraction oracle: nearest-even interpolation, exact integer-square-root rounding, and nearest-even normalized output. All output pairs and failure sentinels matched; each run rejected 6,142 out-of-range parameters or near-zero interpolants.
- Coverage included t=0/1/32768/65535/65536/65537, parallel/equal/opposite vectors, zero and low-norm vectors, int16 component extrema, and 30,000 deterministic full-domain random vectors per run. The output radial bound was independently computed by the oracle for each accepted case.
- Mean call latency was 6.9765, 6.9706, and 6.9602 us; maximum observed 8,605, 8,622, and 8,420 cycles. The bounded integer square-root loop and scaling divisions dominate this cost.
- Arduino/Xtensa compile/upload passed. Existing host evidence: GCC strict C11, 500,000 seeded long-double differential cases and radial bounds, Python Fraction oracle, API boundary/atomicity checks. MSVC and ASan/UBSan unavailable.
- Useful for occasional 2D direction blending in fixed-point embedded graphics or orientation/sensor paths where normalized direction is needed. Not useful for high-rate loops without a measured budget, general 3D quaternion interpolation, or cases where a float FPU or simpler lerp is preferable. Near-antipodal/near-zero blends intentionally fail.
