<p align="center"><img src="assets/banner.svg" alt="Geomaris"></p>

# Geomaris

[![C99 CI](https://github.com/Vanderhell/geomaris/actions/workflows/ci.yml/badge.svg)](https://github.com/Vanderhell/geomaris/actions/workflows/ci.yml)

Fixed-width geometry, coordinate transforms, bounding shapes, and spatial predicates.

## Capabilities

The library provides independent C functions for the operations represented by its public headers. Functions are intended for deterministic use in embedded and systems code; consult the API reference for exact mathematical definitions, ranges, and failure behavior.

- C99 implementation with caller-owned inputs, outputs, and state
- Separate source translation units for selective integration
- No required operating-system service or dynamic allocation

## Build and test

```sh
cmake -S . -B build -DGEOMARIS_BUILD_TESTS=ON -DGEOMARIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Link an installed CMake package with `find_package(Geomaris CONFIG REQUIRED)` and `Geomaris::Geomaris`. The namespaced static target is also available through `add_subdirectory()`. Install after building with `cmake --install build --prefix <install-prefix>`. A consumer target uses:

```cmake
find_package(Geomaris CONFIG REQUIRED)
target_link_libraries(app PRIVATE Geomaris::Geomaris)
```

A small call looks like this:

```c
#include <geomaris/geomaris_sector_distance_u32.h>
#include <stdint.h>

int main(void)
{
    const uint32_t gap = geomaris_sector_distance_u32(UINT32_C(0), UINT32_MAX);
    return gap == UINT32_C(1) ? 0 : 1;
}
```

For selective source integration, compile `src/sector_distance_u32.c`, add `include/` to the include path, and include the matching header. Operations with private shared support may require additional `src/` implementation units; use the CMake target when the dependency set is not known.

## Validation status

Direct CTest call sites cover 79/79 callable API declarations. Local GCC, Clang, and MSVC Debug/Release suites pass on this revision; sanitizer evidence is unavailable locally, and the exact-commit Actions workflow was blocked before tests started by GitHub account billing policy, as recorded in [Testing](docs/TESTING.md). The full independent per-API contract and oracle review is still in progress. The repository workflow status is visible on the [Actions page](https://github.com/Vanderhell/geomaris/actions). ESP32-S3 API-level validation for the current source revision: **HW NOT VERIFIED**. Per-function cycles and isolated flash, static RAM, and stack measurements: **NOT MEASURED**. See [Testing](docs/TESTING.md), [Audit](docs/AUDIT.md), and [Performance](docs/PERFORMANCE.md) for the evidence and remaining scope.

## Documentation

- [API reference](docs/API_REFERENCE.md)
- [Functional guide](docs/FAMILY_GUIDE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Testing](docs/TESTING.md)
- [Performance](docs/PERFORMANCE.md)

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
