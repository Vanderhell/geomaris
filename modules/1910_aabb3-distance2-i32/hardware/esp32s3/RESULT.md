# ESP32-S3 device result: rm_aabb3_distance2_i32

## Disposition and purpose

`SPECIALIZED`; isolated from the public API. Category: squared minimum distance between closed integer 3D AABBs, for proximity ranking or squared-threshold checks without square root. Touching/overlapping boxes return zero; a sum beyond uint64 is rejected.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 built the isolated implementation; esptool verified firmware. Image: 311,540 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=146661|exhaustive_pairs=46656|random=100000|oracle_vectors=3000`.

The board checked all 46,656 ordered pairs of the 216 valid boxes with endpoints in [-1,1], then touching/overlap, full INT32 opposite corners, invalid bounds, null output, and output preservation on overflow. It checked 100,000 seeded full-int32 box pairs against widened axis gaps and checked sum behavior. Host arbitrary-precision arithmetic independently verified exact squared distance and uint64 representability for all 3,000 board-emitted rows; all matched.

## Runtime and embedded fit

Full-width endpoint generation/sorting plus the checked distance call averaged 1,141.85 cycles/case (4.758 us) over five 100,000-case runs; range 1,141.79–1,141.95 cycles. This includes input generation and sorting, rather than isolated function latency. Firmware used 311,540 bytes flash and 22,184 bytes global/static data.

Useful for nearest-region ranking or comparisons to squared thresholds in 3D spatial indexes and collision systems. Not useful when only overlap is needed, true Euclidean distance is required, or the boxes are not axis-aligned. Full int32 separation on several axes can exceed uint64; callers must treat false as unrepresentable/invalid rather than a distance value.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare `D3|` rows with arbitrary-precision gap-squared arithmetic.
