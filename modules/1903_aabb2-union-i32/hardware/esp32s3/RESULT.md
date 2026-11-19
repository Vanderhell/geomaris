# ESP32-S3 device result: rm_aabb2_union_i32

## Disposition and purpose

`SPECIALIZED`; retained outside the public API. Category: integer 2D spatial bounds aggregation. Returns the smallest axis-aligned box containing two valid closed boxes, with failure atomicity for invalid endpoints.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 built the isolated C implementation; esptool verified firmware. Image: 311,088 bytes flash, 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=150628|exhaustive_pairs=50625|random=100000|oracle_vectors=3000`.

All 50,625 ordered pairs among the 225 valid boxes with endpoints in [-2,2] were checked. The device also tested degenerate, disjoint, touching, INT32_MIN/MAX, inverted-axis, null-output, and output-preservation cases, then compared 100,000 seeded full-domain valid box pairs against componentwise min/max and containment properties. The board emitted 3,000 additional pairs; independent host min/max results matched all received rows.

## Runtime and embedded fit

Full-domain varying box inputs averaged 630.08 cycles/call (2.625 us) over five 100,000-call runs; range 629.93–630.18 cycles. This timing includes generation/sorting of endpoints plus the call and four result reads, so it is an end-to-end workload measurement rather than isolated function latency. The function has no allocation or persistent state. Firmware used 311,088 bytes flash and 22,184 bytes global/static data.

Useful when several callers need a common validity-checked, failure-atomic AABB merge. Not useful when bounds are already validated and local min/max is clearer, or when an AABB struct already defines the project contract. This computes an enclosing rectangle and may include empty space between disjoint boxes; it is not exact set union.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare emitted `A2|` rows with componentwise endpoint min/max.
