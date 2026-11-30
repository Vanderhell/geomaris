# ESP32-S3 validation: `rm_line_side_i32`

## Result and category

PASS on the RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Category: computational geometry / exact orientation predicate. Given a directed line and point with int32 coordinates, it returns left, right or collinear without forming an overflowing signed determinant.

```text
RMDEVICE|DONE|checks=315633|exhaustive=15625|extreme_cases=7|invalid=2|random_properties=100000|oracle_rows=1024
```

## Coverage

- All 15,625 six-coordinate tuples in `[-2,2]^6`, compared with an int64 determinant reference safe on this reduced domain.
- Seven full-range endpoint/point cases, including determinants larger than signed int64; endpoint reversal property checked on board.
- Degenerate line and null output rejection with output preservation.
- 100,000 deterministic full-int32 tuples checked for endpoint-reversal antisymmetry and collinearity at the line start.
- 1,024 streamed full-int32 tuples, including extremes and random coordinates, checked against Python arbitrary-precision signed determinants.
- Candidate Python suite: 3 passed. Production C regression compiled with strict GCC C11 flags and passed.

## Runtime and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified upload. Validation firmware used 312,448 bytes flash and 22,184 bytes global/static RAM.

Five 100,000-call runs averaged 359.55 cycles/call (1.498 us at 240 MHz) for the exact API and 304.53 cycles/call (1.269 us) for a direct int64 determinant on the same bounded coordinate range, a 1.18x ratio. The int64 baseline is only safe here and cannot replace the full-domain implementation. Both loops include identical bounded input generation and checksum work.

## Reproduction

Build and upload with the FQBN above, then run:

```powershell
python research/batch_0001_1000/0481_rm_line_side_i32/embedded/esp32s3/verify_device.py
```

The verifier computes the exact determinant with Python arbitrary-precision integers and checks all 1,024 emitted rows.
