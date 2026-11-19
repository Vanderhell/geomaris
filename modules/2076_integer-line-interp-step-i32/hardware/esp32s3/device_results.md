# ESP32-S3 device validation

- Board: ESP32-S3 rev v0.2, USB-Serial/JTAG, COM36, 240 MHz; Arduino ESP32 core 3.3.10.
- Flash/RAM: test sketch 279,039 bytes flash and 21,436 bytes global RAM; includes harness.
- Oracle: independent Python integer recurrence for signed endpoint delta, quotient/remainder phase distribution, monotonic movement, terminal endpoint, and FNV hash of every returned code/state. Checks invalid initialization and that malformed/null-state steps do not mutate state.
- Cases per run: 13 configurations, including increasing/decreasing full INT32 span, small movement over 100,000 intervals, equal endpoints, 1-step endpoints, zero intervals, phase>=intervals, null initialization, corrupted state and null step state.
- Stability run: five 100,000-interval sequences plus a 99,991-interval sequence and two one-interval sequences; each is advanced through completion and a subsequent DONE result. Each run checked 600,002 actual step calls. Three runs total: 1,800,006 calls, zero hash/state mismatches.
- Timing at 240 MHz: mean 0.36380, 0.36296, 0.36300 µs/call; maximum observed 2,109 cycles on first run and 1,167 on later runs. Interrupt outliers are possible; this is not a WCET bound.
- Stability: per-sample state hashes, final endpoint, completion count and error phase matched the independent oracle on all runs.
- Use: deterministic fixed-duration integer ramps/line interpolation where endpoint exactness and monotonic per-step updates matter.
- Limitation: caller-owned struct must remain intact; stateless random-access interpolation may be simpler if only isolated samples are needed. Harness footprint is not incremental primitive cost.
