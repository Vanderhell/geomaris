# ESP32-S3 validation: `rm_capsule_contains2_i32`

## Result

PASS on the RoundMath ESP32-S3 dongle v0.2 (240 MHz, COM36, USB-Serial/JTAG). Device marker:

```text
RMDEVICE|DONE|checks=162508|exhaustive=62500|bounded_random=100000|fullwidth_oracle_rows=3000
```

All 3,000 full-width device records matched the independent arbitrary-precision Python oracle. The on-device checks cover the smaller domain and selected edges, where an independent int64 reference can evaluate the geometry without overflowing.

## Coverage

- 62,500 exhaustive combinations: each of the six coordinates ranges over [-2,2], with radius 0..3.
- Eight explicit cases: zero-length capsule disk, exact and just-outside disk/side/endpoint-cap boundaries, horizontal full-int32 endpoint span, and full-int32 diagonal span.
- 100,000 deterministic random cases with coordinates in [-1000,1000] and radius in [0,1000], checked against a separately written bounded int64 projection/cross-product reference.
- 3,000 deterministic full-int32 coordinates and uint32 radii streamed from device. Host oracle uses Python arbitrary-precision projection and squared-distance arithmetic; every row matched.
- Five timing runs of 100,000 varied calls, with a volatile checksum.

The firmware test marker reports 162,508 checks: 62,500 exhaustive + 8 explicit + 100,000 bounded random. The streamed full-width records are differential checks and are counted separately.

## Build and target cost

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified upload to COM36. Arduino reported 313,420 bytes flash and 22,184 bytes global/static RAM for the complete validation firmware. These values include the serial test harness and are not a link-map isolation of the primitive.

Measured `cycles/call avg=2266.33 min=2262.49 max=2268.35` (about 9.443 us average at 240 MHz). The timed loop includes six bounded-coordinate PRNG/modulo operations, radius generation and checksum work as well as the capsule call. It is a mixed-workload figure and must not be interpreted as function-only latency. No stack watermark was collected.

## Reproduction

Compile the `esp32s3` sketch with the FQBN above, upload to COM36, then run:

```powershell
python research/batch_1001_2000/1914_rm_capsule_contains2_i32/embedded/esp32s3/verify_device.py
```

The verifier resets the board, evaluates each `CAP2` record with `oracle/oracle.py`, requires 3,000 records and the firmware `DONE` marker, and prints the timing line and device test counts. Deterministic seed: `0xAABB1914`.
