# ESP32-S3 device results

- Primitive: `rm_rotation_matrix3_orthogonality_hint_q` (SPECIALIZED), matrix diagnostics.
- Target: ESP32-S3, 240 MHz, Arduino-ESP32 core 3.3.10, USB Serial/JTAG. Firmware footprint: 278,711 bytes flash and 21,436 bytes globals.
- Each of three independent device runs checked 17,004 matrices: four directed inputs, 12,000 seeded bounded Q1.30 matrices, and 5,000 matrices generated from normalized random quaternions. All outputs matched the independent exact-integer Python oracle; the two out-of-domain directed matrices were rejected as expected.
- Across runs, mean call time was 2.4833–2.5071 us; maximum observed duration was 4,108 cycles. The maximum residual among generated rotation matrices was 1,755,154,613 raw Q2.60 units; p95 was 1,299,730,753. Maximum residual over all valid random matrices was 2,924,314,229,113,682,412 raw units.
- Host benchmark (GCC 16.1, `-O2`, x86_64): 100,000 direct checks in 3 ms versus 10 ms for transpose-compose-identity-check alternative; 10,000 repeated compositions ended at residual 27,429,099,719,910,984 raw Q2.60.
- Validation: strict GCC C99 with `-fanalyzer`, Clang 22 GNU Windows-target build, Python oracle/differential suite (12,003 full-domain matrices), Arduino/Xtensa compile and upload, and 3 device runs passed. MSVC and ASan/UBSan were unavailable.
- Interpretation: exact row-orthogonality residual diagnostic; not a complete SO(3) validity test, since determinant and handedness are not checked. Caller must select application-specific tolerance.
