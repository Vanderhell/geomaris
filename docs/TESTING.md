# Geomaris testing

## Registered tests and API coverage

`GEOMARIS_BUILD_TESTS=ON` registers a CTest executable for each public header, a combined C++98 public-header build, a whole-object link check, and the C tests under `tests/`. All **79/79 callable API declarations** in `include/geomaris/` have a direct call in a CTest-wired source. The original 72 test source bodies were preserved after include/namespace normalization; 71 are body-identical and the matrix scaling test adds the reproduced Release regression. API direct-coverage tests, a whole-object link test, and the q-normalize-vector3 differential oracle are registered. Three historical tests under `tests/excluded/` remain preserved but are not registered by CTest. This syntactic count does not prove every semantic boundary or failure contract is covered.

Release test checks remain active: CMake undefines `NDEBUG` for test targets (`-UNDEBUG` on GCC/Clang, `/UNDEBUG` on MSVC). The six optional wide-integer reference tests require `__int128`; they ran under GCC and Clang and were skipped for MSVC.

## Reproduce

```sh
cmake -S . -B build -DGEOMARIS_BUILD_TESTS=ON -DGEOMARIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
cmake -S . -B build-release -DGEOMARIS_BUILD_TESTS=ON -DGEOMARIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --config Release
ctest --test-dir build-release -C Release --output-on-failure
```

## Current source revision results

The original 80 module packages (313 files) are preserved under
`tests/oracle/legacy_modules/`. They are archival evidence only and are not counted among
the prior revision?s 154 registered CTest entries. The separately maintained 72 root
and excluded test programs described below remain the source of current CTest
coverage.

- GCC 16.1.0, WinLibs POSIX/UCRT, Debug: **154/154 PASS**.
- GCC 16.1.0, WinLibs POSIX/UCRT, Release: **154/154 PASS**.
- Clang 22.1.8 targeting `x86_64-w64-windows-gnu`, Debug: **154/154 PASS**.
- Clang 22.1.8 targeting `x86_64-w64-windows-gnu`, Release: **154/154 PASS**.
- MSVC 19.42.34444, Debug: **148/148 PASS**; six optional `__int128` reference tests not available.
- MSVC 19.42.34444, Release: **148/148 PASS**; six optional `__int128` reference tests not available.
- Installed `Geomaris::Geomaris` package consumer with GCC Release: **1/1 PASS**.
- GCC ASan: **NOT RUN**; this Windows GCC installation has no `libasan` runtime.
- GCC UBSan: **NOT RUN**; this Windows GCC installation has no `libubsan` runtime.
- Clang sanitizer runs: **NOT RUN**; available Windows Clang toolchain could not link its ASan runtime, and WSL access was denied.
- GitHub Actions run [45689194975](https://github.com/Vanderhell/geomaris/actions/runs/45689194975) on commit `4127992075fdd8c9463b156cfe84f9fb98c6199b`: **BLOCKED BEFORE JOB START**. GitHub annotations cite failed recent account payments or a spending limit. No CI test steps executed, so this is not a code-test result.

These results establish host build and test execution only. Independent contract and oracle review remains in progress.

After registering `q_normalize_vector3_differential`, the source tree reconfigured to 156 tests. On the current code, GCC 16.1.0 WinLibs POSIX/UCRT strict C99 Release built successfully and the full CTest run passed **156/156** (30.50 seconds for the new exhaustive/differential normalization test; 42.95 seconds total). The new test includes 16,777,216 small-domain vectors, 343 boundary triples, 100,000 deterministic full-range vectors and invalid/aliased output preservation. This current result does not update the older Clang/MSVC or remote CI rows above; those configurations have not been rerun with this test.

## Hardware evidence

Current revision API-level ESP32-S3 validation: **HW NOT VERIFIED**. The earlier project-level `GEOMARIS_ALL48_PASS` record does not establish current-source API-by-API coverage. No current per-API cycle, flash, RAM, or stack measurement is claimed.


## Linear lookup error differential coverage

The direct geomaris_lut_linear_error_i32 test adds 100,000 fixed-seed full-int32 differential cases (sample counts 2..17), the maximum supported count of 65,536 with alternating INT32_MIN/INT32_MAX values, endpoint/extreme patterns, and invalid-pointer/count checks for unchanged output. The independent reference evaluates the exact rational deviation in the rearranged form `(sample[i] - first) * span - (last - first) * i`; results are compared exactly. GCC 16.1.0 strict C99 Release CTest passed 155/155. GitHub Actions run 46441895132 failed all nine jobs before any job step started; this run executed no tests and is NOT RUN remotely.

## Current API naming migration

Three public APIs were renamed to remove historical experiment labels; source algorithms were preserved. Current MSVC 19.42.34444.0, Visual Studio 2022 x64, strict warnings: Debug **150/150 CTest PASS**, Release **150/150 CTest PASS**. This includes the preserved 16,777,216-case small-domain vector-normalization test.
