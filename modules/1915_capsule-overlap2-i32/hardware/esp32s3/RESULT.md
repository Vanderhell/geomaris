# ESP32-S3 validation: `rm_capsule_overlap2_i32`

## Result

PASS on the RoundMath ESP32-S3 dongle v0.2, 240 MHz, COM36 (USB-Serial/JTAG). Device marker:

```text
RMDEVICE|DONE|checks=159056|exhaustive=59049|bounded_random=100000|fullwidth_oracle_rows=3000
```

All 3,000 full-domain device records matched the arbitrary-precision Python oracle. On-device checks in the bounded domain use a separately written int64 reference whose intermediate products fit by construction.

## Coverage

- 59,049 exhaustive capsule-pair/radius tuples: endpoints from [-1,1] x [-1,1], radii 0..2.
- Five explicit cases for crossing centerlines, exact tangency, separated zero-radius segments, a degenerate 3-4-5 point capsule and collinear overlap.
- Two opposite INT32-corner point-capsule checks: UINT32_MAX radii overlap; zero radii are disjoint.
- 100,000 deterministic bounded random pairs, coordinates [-1000,1000] and radii [0,1000], checked against bounded int64 reference.
- 3,000 deterministic full-int32 coordinate / uint32 radius input pairs streamed from the board and checked by `oracle/oracle.py` using Python arbitrary-precision integers.
- Five timing runs, each 100,000 varied calls with a volatile checksum.

## Build and measurements

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. The source/header copied from the isolated implementation were built and uploaded to COM36 with esptool verification. Arduino reported 315,244 bytes flash and 22,184 bytes global/static RAM for the complete firmware including its test harness.

Measured `cycles/call avg=6082.22 min=6060.08 max=6095.94` (about 25.34 us average at 240 MHz). The timed loop includes generation of eight bounded coordinates, two radii, the predicate and checksum updates; it is not function-only latency. Stack watermark was not measured.

## Reproduction

Compile the sketch with the FQBN above, upload to COM36, then run:

```powershell
python research/batch_1001_2000/1915_rm_capsule_overlap2_i32/embedded/esp32s3/verify_device.py
```

The verifier resets the board, checks every `COV2` row against the independent Python oracle, requires 3,000 rows and the firmware `DONE` marker, and reports the timing/count lines. Deterministic PRNG seed: `0xAABB1519`.
