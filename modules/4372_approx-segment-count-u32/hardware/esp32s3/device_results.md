# ESP32-S3 device results

- Primitive: `rm_approx_segment_count_u32` (SPECIALIZED), exact minimum number of sampled linear segments under a fixed absolute raw-value tolerance.
- Target: ESP32-S3 v0.2, 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Firmware flash 278,899 bytes; globals 22,460 bytes; function uses a 512-byte `uint16_t[256]` DP array on stack.
- Three runs of 47 cases each (141 total) matched the independent Python `Fraction` shortest-path oracle. Cases covered counts 2, 3, 7, 32, 128, 256; constant and alternating `INT32_MIN`/`INT32_MAX` inputs; zero and `UINT32_MAX` tolerance; seeded full-width arrays; null pointer and invalid count atomicity.
- Mean per-call latency by run: 54,029.408 us, 54,231.700 us, and 54,053.714 us. Maximum observed call: 185,020,969, 185,020,424, and 185,020,306 cycles (about 0.77 s), for a 256-sample all-interval-feasible cubic stress input. These are measured observations, not WCET bounds.
- Compile, upload/hash verification, and all device/oracle comparisons passed. The high worst-case cost confirms this is suitable for offline table sizing or commissioning tools only, not a high-rate MCU control path.
