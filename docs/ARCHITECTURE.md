# Geomaris architecture and integration

## Product layout

- `include/geomaris/`: self-contained public API and value-type headers.
- `src/`: individually selectable C implementation units.
- `src/internal/geomaris_internal/`: private shared representations and helpers; these headers are not installed.
- `tests/`: registered host tests and external-package consumer checks.
- `tests/oracle/legacy_modules/`: preserved original research module packages;
  these snapshots are retained for provenance and are not part of production
  targets or installation.
- `cmake/`: package configuration template.

The static target is `Geomaris::Geomaris`. CMake defines the public C99 requirement on the library target, keeps strict warnings target-local, and installs an exported package for `find_package(Geomaris CONFIG REQUIRED)`. Tests are opt-in for consumers.

## CMake use

```cmake
find_package(Geomaris CONFIG REQUIRED)
target_link_libraries(app PRIVATE Geomaris::Geomaris)
```

`add_subdirectory()` is supported. A consumer may compile selected `.c` files directly; each selected operation's private source dependencies must also be included.

## Portability

Public headers include their standard dependencies and use C linkage when included from C++. Product APIs retain C99-compatible fixed-width integer types. Compiler-extension oracle tests remain separate and optional.
