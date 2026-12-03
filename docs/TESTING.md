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

## Feasible interval intersection

The direct test now includes the public header and uses Release-active checks. It covers the 2,401 small-domain interval combinations, endpoint and full-range cases, disjoint/invalid intervals, aliased or NULL outputs, output preservation and 200,000 deterministic full-width interval pairs. The reference computes `max(lower bounds)` and `min(upper bounds)` independently; valid intersections are also checked for operand-order symmetry. Generated signed inputs avoid implementation-defined narrowing.

On this test revision the direct test compiled with strict C99 warnings and passed GCC 16.1.0 and Clang 22.1.8 Debug/Release (`NDEBUG`). Full CTest and MSVC were not rerun for this test-only change. Production code was unchanged.
