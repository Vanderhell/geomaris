# Geomaris

**Collection II status: imported for review; not release-ready.**

Vectors transforms geometric shapes and spatial predicates.

This standalone project tree was generated from the PrimitiveCore candidate
catalog. It contains 80 candidate package directories. The
package sources and their original tests/hardware records are preserved in
`modules/`; staged C sources are in `src/`, public headers in `include/`, and
imported test executables are registered with CTest. `catalog/modules.csv`
records the source path and assignment evidence for every candidate.

Initial artifact counts: 77 candidates with headers,
78 with C sources, 55 with
C test sources, and 42 with an existing ESP32-S3
result record. Imported hardware reports are historical evidence, not a new
run on this project build. 67 malformed generated source include lines
were repaired in the staged copies to point at that module's matching public
header; original packages under `modules/` retain provenance. No algorithm was
changed by this staging script.

## Build and test

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DSTRICT_WARNINGS=ON
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

The imported package tests are initial smoke/boundary tests. This project still
requires independent audit, direct-API coverage review, differential/property
tests, compiler/sanitizer validation, documentation review, and current device
validation before a release claim.
