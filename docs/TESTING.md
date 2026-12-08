# Testing

## Build and run

The library test suite is registered with CTest. A strict Release build can be configured and run with:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DGEOMARIS_BUILD_TESTS=ON -DGEOMARIS_STRICT_WARNINGS=ON
cmake --build build --config Release --parallel
ctest --test-dir build --config Release --output-on-failure
```

Use a separate build directory for Debug builds. With a single-configuration generator, set CMAKE_BUILD_TYPE to Debug or Release at configure time. With a multi-configuration generator, select the configuration with --config for build and -C for CTest.

Test cases are maintained in the tests directory. Optional extended or compiler-specific test targets are controlled by the CMake options documented in the root CMakeLists.txt.

## Direct-call coverage and sanitizer validation ? 2026-12-08

- Direct API call scan: 79/79 public callable functions are called from test source compiled into a CTest-registered executable. This records direct call coverage; it is not branch or exhaustive correctness coverage.
- Sanitizers: MSYS2 Clang 22.1.7, Debug, `-fsanitize=address,undefined` ? configure, build and all registered CTest tests passed.
- Host matrix: GCC 16.1.0 and Clang 22.1.8 (Windows GNU target), Debug and Release; MSVC 19.42.34444.0, Debug and Release ? configure, build and CTest passed.


## ESP32-S3 hardware validation ? 2026-12-08

- Result: `GEOMARIS_HW_ALL_PASS`, 60/60 registered test programs passed; first failed test index 0.
- Target: ESP32-S3 revision v0.2 at 240 MHz.
- Toolchain: ESP-IDF v5.5.1, Xtensa GCC (version recorded in the build toolchain; build used `-O3` and retained test checks with `-UNDEBUG`).
- The harness exercised the host test programs selected for embedded compilation, including seeded, boundary and exhaustive reduced-domain cases. The full 16,777,216-case host sweep in the vector-normalization test is reduced on device; 100,000 deterministic seeded vectors and boundary cases still run there.
- The app image was written only to the application slot at `0x10000`; the bootloader, partition table and NVS were not modified.
- This result verifies these 60 test programs on this device. It is not a measurement of every execution path or a proof of whole-domain correctness.
