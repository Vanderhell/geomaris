# ESP32-S3 device result: rm_aabb2_distance2_i32

## Disposition and purpose

`SPECIALIZED`; isolated from the public API. Category: exact squared proximity between closed integer 2D AABBs. Computes axis gaps, squares them, and returns their sum without a square root; an unrepresentable uint64 sum is rejected.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 built the isolated C implementation; esptool verified firmware. Image: 311,388 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=150631|exhaustive_pairs=50625|random=100000|oracle_vectors=3000`.

The device tested all 50,625 ordered pairs of the 225 valid small boxes in [-2,2], plus overlapping, touching, separated, INT32 endpoint and squared-sum overflow cases. It ran 100,000 seeded full-int32 valid box pairs against a separately written widened-gap/square/sum reference; invalid bound, null output, and failure-output preservation were checked. The board emitted 3,000 full-range pairs. Host arbitrary-precision arithmetic independently checked both success/failure status and exact squared distance for every row; all matched.

## Runtime and embedded fit

Full-domain endpoint generation, sorting, and checked distance calls averaged 702.86 cycles/case (2.929 us) over five 100,000-case runs; range 702.84–702.91 cycles. This is end-to-end workload timing, including input generation and sorting, rather than isolated function latency. Firmware used 311,388 bytes flash and 22,184 bytes global/static data.

Useful for ranking nearby regions or comparing distance against a squared threshold without square root. Not useful when only overlap is needed, exact Euclidean distance is needed, or box coordinates are already validated and local arithmetic is simpler. Full int32 corner distances can exceed uint64 after squaring both axes, so callers must handle failure explicitly.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare `D2|` rows against arbitrary-precision gap-squared arithmetic.
