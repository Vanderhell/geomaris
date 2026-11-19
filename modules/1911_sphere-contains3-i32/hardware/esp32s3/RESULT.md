# ESP32-S3 device result: rm_sphere_contains3_i32

## Disposition and purpose

`SPECIALIZED`; isolated from the public API. Category: exact integer 3D sphere membership. Tests whether a point lies inside a closed sphere without square root, floating point, or materializing a potentially overflowing three-axis squared-distance sum.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 built the isolated C implementation; esptool verified firmware. Image: 310,672 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=162505|exhaustive=62500|random=100000|oracle_vectors=3000`.

Exhaustive coverage included all 5^6 center/point coordinate combinations and radii 0..3 (62,500 cases), with 3-4-5 boundary, one-outside, zero-radius, and opposite INT32 extremes. Another 100,000 seeded full-domain center/point/radius cases matched the checked remaining-radius-budget reference. The board emitted 3,000 full-width cases; host arbitrary-precision sum-of-squares comparisons matched every received result.

## Runtime and embedded fit

Full-width randomized calls averaged 509.15 cycles (2.122 us) over five 100,000-call runs; range 509.06–509.25 cycles. Early exit can reduce work when an axis alone exceeds the radius budget. Firmware used 310,672 bytes flash and 22,184 bytes global/static data.

Useful for integer sensor proximity gates, collision checks, and voxel neighborhood filters that need only a boolean answer. Not useful when exact distance is needed, floating geometry is used, or a simpler overlap predicate suffices. A checked distance-output API has different semantics and may fail where this boolean result can still be decided.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare `SP3|` rows using arbitrary-precision sum of three squared deltas.
