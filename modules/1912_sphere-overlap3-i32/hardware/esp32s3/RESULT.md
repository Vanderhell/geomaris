# ESP32-S3 device result: rm_sphere_overlap3_i32

## Disposition and purpose

`SPECIALIZED`; isolated from the public API. Category: exact closed-sphere intersection for integer 3D centers and uint32 radii. Tangency and containment count as overlap. The portable two-word arithmetic compares squared center distance with squared radius sum without floating point or overflowing a 64-bit intermediate.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 built the isolated C implementation; esptool verified firmware. Image: 311,028 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=350004|exhaustive=250000|bounded_random=100000|fullwidth_oracle_rows=3000`.

The device exhaustively checked all 250,000 combinations of six center coordinates in [-2,2] and both radii in 0..3 using a bounded uint64 reference. It checked 100,000 further bounded randomized cases, plus explicit opposite INT32 corners and UINT32_MAX radii. The sketch emitted 3,000 full-width coordinate/radius cases; Python arbitrary-precision arithmetic independently evaluated the exact relation for every received row, with no mismatches. This host oracle covers values whose 66-bit sums cannot be represented by device uint64.

## Runtime and embedded fit

Full-width varied calls averaged 573.65 cycles (2.390 us) over five 100,000-call runs; range 573.63–573.67 cycles. The timing includes random input generation and does not isolate function-only cost. No heap, tables, or persistent state. Firmware used 311,028 bytes flash and 22,184 bytes global/static data.

Useful for 3D proximity and collision decisions when exact boolean overlap is enough and center/radius values use integer units. Not useful when penetration depth, contact normal, or exact distance is needed. For point-in-sphere, #1911 has a narrower contract. Floating geometry may suit systems already using an FPU, subject to required precision.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare `SO3|` rows using arbitrary-precision sum of squared deltas and squared summed radii.
