# ESP32-S3 device result: rm_polygon_winding_number_i32

## Disposition and purpose

`ACCEPTED`, integrated in production. Returns a signed winding count for an ordered closed polygon and a query point; nonzero means inside under the nonzero winding rule. Points on an edge/vertex are rejected without changing output. Category: full-int32 embedded geometry for map regions, collision, graphics and mesh membership, including self-intersecting rings.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; standalone sketch links production polygon and exact `line_side_i32` sources.
- esptool verified firmware; flash 312,472 bytes, globals/statics 22,184 bytes. Polygon vertex memory is caller-owned; no heap use.

## Device tests

PASS marker: `RMDEVICE|PASS|checks=165614|exhaustive=65610|random=100000|properties=10000|replay=5000x2`.

An independent exact signed-product cross oracle applied the half-open crossing rule and separate segment-boundary detection. It checked all 65,610 tuples comprising 3/4-vertex polygons and query points over the 3x3 coordinate grid, including degenerate/self-intersecting and boundary cases; four full-int32 extreme-square cases; and 100,000 seeded full-width polygons/points (3..12 vertices). Ten thousand cases checked cyclic rotation invariance and winding sign reversal; 5,000 full-width queries replayed identically twice. Invalid short/null input and boundary output preservation were checked.

## Runtime and embedded fit

A four-edge square query averaged 628.35 cycles (2.62 us) for bounded coordinates and 658.47 cycles (2.74 us) across full-int32 coordinates at 240 MHz. Both benchmarks used varying interior points and an observable checksum. The bounded run deliberately avoids edge points because boundary is an invalid result by contract.

Useful when firmware performs exact integer point-in-polygon queries over full int32 coordinates. Work scales linearly with vertex count and the caller owns memory, so use a suitable bound for real-time loops. Not useful for applications needing boundary classification as inside/outside, degenerate-ring recovery, distances, or barycentric values. Narrow coordinate ranges can use smaller local arithmetic.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; the sketch includes the production source/dependency and independent oracle. Read USB serial at 115200 baud.
