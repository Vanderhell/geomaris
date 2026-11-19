# ESP32-S3 device result: rm_aabb3_union_i32

## Disposition and purpose

`SPECIALIZED`; retained outside the public API. Category: integer 3D spatial-bound aggregation. Returns the smallest closed axis-aligned box containing two valid boxes in min-x/min-y/min-z/max-x/max-y/max-z order.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 built the isolated C implementation; esptool verified firmware. Image: 311,472 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=146660|exhaustive_pairs=46656|random=100000|oracle_vectors=3000`.

The board tested all 46,656 ordered pairs among the 216 valid boxes with endpoints in [-1,1]. It checked full INT32_MIN/MAX bounds, an inverted axis, null output, and unchanged six-element output on failure. It then tested 100,000 seeded full-int32 box pairs with enclosure properties. The sketch emitted 3,000 oracle records; every complete row received by the host matched independent componentwise min/max.

## Runtime and embedded fit

Full endpoint generation, sorting, merge and result use averaged 1,051.12 cycles/case (4.380 us) over five 100,000-case runs; range 1,051.08–1,051.22 cycles. This includes generating/sorting all six axes and is not isolated function latency. No heap or persistent state. Firmware used 311,472 bytes flash and 22,184 bytes global/static data.

Useful when multiple spatial callers need a shared checked merge operation. Not useful when direct min/max is clearer, a common AABB type already exists, or only exact set union is wanted; the enclosing box may contain empty space. Six scalar inputs and outputs are verbose, which supports keeping this specialized.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare `A3|` rows by componentwise min/max.
