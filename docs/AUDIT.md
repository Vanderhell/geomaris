# Audit summary

## Public API and build

- 79 callable public functions are declared under include/geomaris/.
- The CMake package exports Geomaris::Geomaris and supports installation and find_package consumption.
- All public APIs have direct test calls in enabled test sources.

## Confirmed defects corrected

The matrix scaling operation previously rejected the representable result for value INT16_MIN, factor_q 1, and frac_bits 1 in an optimized MSVC build. The signed rounding path was corrected, and a regression test now covers the exact case, the full int16 input range, and deterministic vectors.

Two affine inverse operations also referenced an undefined checked-subtraction helper, preventing complete linking. A private overflow-checked implementation was added and covered by direct failure-preservation cases and whole-object linking.

## Host evidence

- GCC 16.1.0 strict C99 Release: 156/156 CTest PASS on the latest differential-test revision.
- MSVC 19.42 Debug and Release: 150/150 PASS on the preceding API naming revision.
- Clang 22.1.8 Debug and Release: 154/154 PASS on an earlier full-suite revision.
- Installed package consumer: GCC Release, 1/1 PASS.

The counts refer to their stated revisions. Tests are finite evidence, not proof over every input.

## Remaining limits

ASan and UBSan: NOT RUN. Current ESP32-S3 API validation: HW NOT VERIFIED. Per-API timing and isolated flash, static RAM, and stack: NOT MEASURED. Complete independent contract review remains open.