# ESP32-S3 device result: rm_triangle_centroid_i32

## Disposition and purpose

`ACCEPTED`, integrated in production. Computes each coordinate of a triangle's vertex-average centroid, rounded to the nearest integer. Degenerate triangles are valid because the operation depends only on the three vertices. Category: embedded integer geometry for triangle meshes, map regions, graphics, and centroid-based positioning.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; standalone harness links production `triangle_centroid_i32.c` and `mean3_i32.c`.
- esptool verified firmware; flash 311,156 bytes, globals/statics 22,184 bytes. Candidate is stateless and allocation-free.

## Device tests

PASS marker: `RMDEVICE|PASS|checks=115628|exhaustive=15625|random=100000|properties=10000|replay=5000x2`.

The independent reference uses exact int64 coordinate sums and nearest-third rounding. Tests covered all six coordinates in [-2,2] (15,625 tuples including degenerate cases), int32 endpoints, null/aliased output rejection with output preservation, and 100,000 seeded full-width tuples. Ten thousand cases checked cyclic vertex permutation and translation invariance; a seeded 5,000-tuple replay was identical twice. The mean is verified inside each axis's vertex range by construction in the reference checks.

## Runtime and embedded fit

At 240 MHz, mean call cost was 519.99 cycles (2.17 us) for bounded coordinates and 675.37 cycles (2.81 us) for full-width random coordinates. Each call used varying values and fed an observable checksum.

Useful when firmware needs a reproducible integer centroid from three grid coordinates. The operation does not require a nondegenerate triangle. If fractional centroid precision, area weighting, or a polygon centroid is needed, use a wider/fixed-point or application-specific geometry contract. The function is small and bounded; a local sum/divide is an equivalent alternative if shared API behavior is unnecessary.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. The included sketch and production dependencies are captured alongside this result. Read USB serial at 115200 baud.
