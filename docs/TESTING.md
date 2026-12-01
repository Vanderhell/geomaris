# Testing

## Run the test suite

```sh
cmake -S . -B build -DGEOMARIS_BUILD_TESTS=ON -DGEOMARIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory with CMAKE_BUILD_TYPE=Release for optimized validation. CMake keeps test checks active in Release.

## Recorded results

- GCC 16.1.0 strict C99 Release: 156/156 CTest PASS on the latest test revision.
- MSVC 19.42 Debug and Release: 150/150 PASS on the preceding API naming revision.
- Clang 22.1.8 Debug and Release: 154/154 PASS on the earlier full-suite revision.
- Installed Geomaris CMake package consumer: 1/1 PASS with GCC Release.

The matrix scaling regression checks the exact INT16_MIN case, all int16 inputs, deterministic additional vectors, and output behavior on invalid parameters. Public API test counts do not imply exhaustive semantic coverage.

ASan and UBSan: NOT RUN. ESP32-S3 API-level validation: HW NOT VERIFIED. Per-API cycles and isolated flash, static RAM, and stack: NOT MEASURED.