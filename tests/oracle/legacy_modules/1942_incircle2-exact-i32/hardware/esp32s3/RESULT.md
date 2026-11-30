# ESP32-S3 validation: `rm_incircle2_exact_i32`

## Result

PASS on RoundMath ESP32-S3 dongle v0.2, 240 MHz, COM36 (USB-Serial/JTAG). Device marker:

```text
RMDEVICE|DONE|checks=206572|exhaustive=6561|explicit_cases=11|bounded_random=100000|winding_checks=100000|oracle_rows=3000
```

All 3,000 full-int32 device records matched the Python arbitrary-precision determinant oracle, including both non-collinear signs and collinear failure/output preservation.

## Coverage

- 6,561 exhaustive A/B/C/D tuples from the 3x3 coordinate grid, checked against an int64 determinant and an exact orientation degeneracy check.
- Eleven explicit inside, cocircular, outside, reversed-winding, collinear, duplicate, INT32-extreme and null-output cases.
- 100,000 seeded bounded random quadruples in [-1000,1000], checked against an independently written int64 determinant reference.
- 100,000 winding reversal properties: valid triangles reverse the in-circle sign when B/C are exchanged; collinear triangles remain failure and preserve the sentinel output.
- 3,000 deterministic full-int32 quadruples streamed from device and evaluated using Python big integers.
- Five target timing runs of 100,000 full-width calls with a volatile checksum.
- Two Python oracle tests passed; strict GCC C candidate harness passed; GCC DLL differential passed explicit edge witnesses and 100,000 full-domain random quadruples.

The firmware count is 6,561 + 11 + 100,000 + 100,000 = 206,572. Streamed oracle rows are counted separately.

## Reference correction

The first random bounded-reference sketch used coordinates up to +/-1,000,000. Its int64 determinant overflowed on one case; Python arbitrary-precision evaluation agreed with the candidate result. The final separate int64 reference uses [-1000,1000], which keeps all determinant products and their sum within int64. Full-int32 behavior is verified with the independent host oracle for each streamed row.

## Build and measurements

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. The candidate plus copied production `rm_orient2_exact_i32` and `rm_line_side_i32` sources were built and uploaded to COM36; esptool verified the image. Arduino reported 314,380 bytes flash and 22,184 bytes global/static RAM.

Measured `cycles/call avg=3536.14 min=3535.80 max=3536.92` (about 14.734 us average at 240 MHz). The timed loop includes eight full-width PRNG coordinate conversions, the predicate and checksum update; it is not function-only latency. Stack watermark was not measured.

## Reproduction

Compile and upload with the FQBN above. The sketch prints `READY|INC` and waits for a host byte before starting. Then run:

```powershell
python research/batch_1001_2000/1942_rm_incircle2_exact_i32/embedded/esp32s3/verify_device.py
```

The verifier opens COM36 without resetting the waiting target, sends the start byte, checks each `INC` record against an exact determinant and requires the firmware `DONE` marker plus 3,000 records. Seed: `0x1942C0DE`.
