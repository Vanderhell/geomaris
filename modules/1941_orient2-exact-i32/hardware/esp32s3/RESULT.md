# ESP32-S3 validation: `rm_orient2_exact_i32`

## Result

PASS on RoundMath ESP32-S3 dongle v0.2, 240 MHz, COM36 (USB-Serial/JTAG). Marker:

```text
RMDEVICE|DONE|checks=215629|exhaustive=15625|extreme_cases=4|bounded_random=100000|cyclic_checks=100000|oracle_rows=3000
```

All 3,000 full-int32 device outputs matched the exact Python integer determinant oracle.

## Coverage

- 15,625 exhaustive ordered point triples from the 5x5 grid [-2,2] x [-2,2], checked against a bounded int64 determinant.
- Four explicit cases for opposite INT32 extremes, duplicate A/B and a vertical extreme.
- 100,000 deterministic bounded random triples in [-1,000,000,1,000,000], checked against bounded int64 determinant.
- 100,000 cyclic orientation invariants on the same random stream.
- 3,000 deterministic full-int32 triples streamed to the host and compared to arbitrary-precision Python determinants.
- Five target timing runs of 100,000 varied full-int32 calls with checksum.
- Candidate C harness, Python oracle tests (2 passed), GCC DLL differential (117,649 exhaustive edge tuples +100,000 full-domain triples) and production C regression all passed.

## Build and measurement

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. The candidate implementation and `rm_line_side_i32` dependency were built from their source files and esptool verified the COM36 upload. Arduino reported 311,216 bytes flash and 22,184 bytes global/static RAM.

Measured `cycles/call avg=562.36 min=562.32 max=562.42` (about 2.343 us at 240 MHz). Input generation converts six xorshift words into full-width int32 coordinates; the timed loop also includes checksum work. This is not isolated function-only latency. Stack watermark not measured.

## Reproduction

Compile and upload the sketch with the FQBN above. The sketch prints `READY|ORI` and waits for one host byte before starting so the full-width stream cannot be lost before the serial reader connects. Then run:

```powershell
python research/batch_1001_2000/1941_rm_orient2_exact_i32/embedded/esp32s3/verify_device.py
```

The verifier opens COM36 without resetting the waiting board, sends the start byte, checks each `ORI` row with Python big integers, and requires the `DONE` marker plus at least 3,000 matched rows. PRNG seed: `0x1941C0DE`.
