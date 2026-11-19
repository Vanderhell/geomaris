# ESP32-S3 device result: rm_polygon_evenodd_contains_i32

## Disposition and purpose

`ACCEPTED`, integrated in production. Classifies a query point against a closed integer polygon using the even-odd fill rule. Category: exact embedded geometry for maps, collision, graphics and mesh regions where parity semantics are desired. Self-intersections follow even-odd semantics; points on edges/vertices return failure without changing output.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; standalone sketch links production even-odd API and exact `line_side_i32` dependency.
- esptool verified image; 312,108 bytes flash and 22,184 bytes global/static data. Vertices are caller-owned; candidate uses no heap.

## Device tests

PASS: `RMDEVICE|PASS|checks=165615|exhaustive=65610|random=100000|properties=10000|replay=5000x2`.

The independent signed-product crossing oracle checked all 65,610 3/4-vertex ring/query tuples over coordinates [-1,1], five explicit full-width square/interior/outside/boundary cases, and 100,000 seeded full-int32 rings (3..12 vertices) and points. Ten thousand cases checked cyclic rotation and reversal invariance; 5,000 full-width cases replayed identically twice. Invalid short/null inputs and boundary output preservation were checked. Self-intersecting and degenerate rings are included in the exhaustive set.

## Runtime and embedded fit

A four-edge square averaged 626.26 cycles/query (2.61 us) for bounded coordinates and 655.45 cycles/query (2.73 us) for full-int32 coordinates at 240 MHz. Timed points varied within the strict interior and results fed a volatile checksum.

Useful when parity-based point-in-polygon semantics are required on an embedded integer geometry path. Winding-number semantics differ for self-intersections; choose intentionally. The scan is O(vertex_count), so bound polygon size for real-time loops. Use another contract if boundary should count as inside/outside or if the application needs distance/area. Caller owns storage.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; the sketch includes production sources and a separate exact crossing oracle. Read USB serial at 115200 baud.
