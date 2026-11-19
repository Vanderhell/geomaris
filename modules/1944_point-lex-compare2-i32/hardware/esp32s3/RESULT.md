# ESP32-S3 validation: `rm_point_lex_compare2_i32`

## Result

PASS on RoundMath ESP32-S3 dongle v0.2, 240 MHz, COM36 (USB-Serial/JTAG). Device marker:

```text
RMDEVICE|DONE|pair_cases=100629|transitivity_triples=15625|extreme_cases=4|bounded_random=100000|antisymmetry_random=100000|oracle_rows=3000
```

All 3,000 full-int32 target rows matched Python tuple ordering.

## Coverage

- 625 exhaustive ordered pairs from the 5x5 grid; direct signed-comparison reference and antisymmetry.
- 15,625 ordered grid triples checked for transitivity of lexicographic non-strict order.
- Four explicit INT32_MIN/INT32_MAX and equal-prefix witnesses.
- 100,000 deterministic random full-width pairs checked against the direct reference, plus 100,000 antisymmetry checks.
- 3,000 deterministic full-int32 pairs streamed to host and checked against Python tuples.
- Five timing runs of 100,000 generated full-width calls with checksum.
- Python tests (2 passed), strict GCC C harness, and DLL differential passed (2,401 exhaustive edge pairs +100,000 seeded full-domain pairs).

## Build and measurement

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. Candidate C/header copied directly from `implementation/` were built and uploaded to COM36; esptool verified the image. Arduino reported 310,780 bytes flash and 22,184 bytes global/static RAM for the complete test firmware.

Measured `cycles/call avg=316.56 min=316.52 max=316.70` (about 1.319 us average at 240 MHz). Timed calls include four PRNG coordinate conversions, comparison and checksum work; this is not isolated function latency.

## Reproduction

Compile and upload with the FQBN above. The sketch prints `READY|LEX` and waits for a host byte. Then run:

```powershell
python research/batch_1001_2000/1944_rm_point_lex_compare2_i32/embedded/esp32s3/verify_device.py
```

The verifier opens COM36 without resetting the waiting target, starts the tests, compares each `LEX` record with Python tuple ordering, and requires 3,000 rows and the `DONE` marker. Seed: `0x1944C0DE`.
