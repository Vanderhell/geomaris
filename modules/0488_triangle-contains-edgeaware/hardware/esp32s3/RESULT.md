# ESP32-S3 device result: rm_triangle_contains_edgeaware_i32

## Disposition and purpose

`ACCEPTED`, already integrated as a production API. Tests whether a full-int32 2D point lies inside or on a nondegenerate closed triangle. Category: integer geometry for collision, region, map, graphics-hit, and mesh queries. Degenerate triangles fail without changing the output.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; standalone test links production `triangle_contains_edgeaware_i32.c` and its `line_side_i32.c` dependency.
- esptool verified the image; flash 311,628 bytes, globals/statics 22,184 bytes. No heap or candidate state.

## Device tests

PASS: `RMDEVICE|PASS|checks=490628|exhaustive=390625|random=100000|properties=10000|replay=5000x2`.

The independent oracle evaluates exact signed cross-product signs using 64-bit difference magnitudes and signed product comparisons. It checked every 8-coordinate tuple in [-2,2] (390,625 cases, including degenerate triangles), three full-int32 extreme-coordinate fixtures, and 100,000 seeded full-width tuples. Ten thousand cases checked cyclic vertex rotation and winding reversal; a 5,000-query seeded sequence replayed identically twice. Repeated vertices, distinct collinear vertices, null output, edge/vertex inclusion, and output preservation on failure were exercised.

## Runtime and embedded fit

At 240 MHz, mean cost was 525.77 cycles/query (2.19 us) for bounded coordinates and 508.74 cycles/query (2.12 us) for full-span int32 vertices; both timed loops used varying points and an observable checksum. Flash and stack cost are larger than a narrow-coordinate local predicate because this reuses exact full-range side tests, but the operation is deterministic and constant-bounded.

Useful for embedded applications with actual integer geometry and full-int32 coordinate safety requirements. Not useful where coordinates have tight known bounds, where barycentric weights/distances are required, or where float tolerance already meets the contract. Degenerate triangles are rejected, not treated as segments or points.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; the sketch contains copies of the production predicate/dependency and exact oracle. Read serial at 115200 baud.
