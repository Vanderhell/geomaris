# ESP32-S3 device validation: rm_lut_linear_error_i32

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Test firmware image: 278,723 bytes flash and 283,580 bytes static internal RAM (21,436 bytes baseline plus 262,144-byte full-domain sample buffer), leaving 44,100 bytes. The large harness buffer is not required by the stateless candidate, whose own workspace is O(1).

The candidate computes the maximum absolute deviation numerator from the endpoint line, represented exactly as numerator/(count-1). Independent Python integer oracle evaluates every interior sample expression directly. Three runs each processed 1,021 sequences: count boundaries, null/invalid inputs with output sentinel preservation, adversarial signed extrema, 1,000 seeded random sequences up to 128 samples, plus full count=65,536 all-zero and linear sequences.

| Run | Sequences | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 1,021 | 0 | 11,239.81 | 3,886,284 |
| 2 | 1,021 | 0 | 11,250.68 | 3,885,221 |
| 3 | 1,021 | 0 | 11,251.50 | 3,886,289 |

All 3,063 calls matched. The longest observed 3.886M cycles is about 16.2 ms for a 65,536-sample call at 240 MHz; it is an observed timing, not a WCET proof. Normal short arrays are much cheaper; aggregate mean is diluted by them. The implementation is O(count), stateless, and suited to offline table generation/calibration checks, not a tight control loop at maximum count. The full-size static harness consumes substantial internal RAM. A preliminary PSRAM-backed harness did not start because PSRAM allocation was unavailable in this build configuration; final tests used the statically allocated internal buffer and all completed.
