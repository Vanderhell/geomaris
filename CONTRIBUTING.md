# Contributing

Keep changes within the documented geometry and transform operations. Preserve C99, fixed-width representations, deterministic behavior, output-on-failure contracts, and existing mathematical semantics.

Before proposing a change, run the strict build and registered tests in Debug and Release:

```sh
cmake -S . -B build -DGEOMARIS_BUILD_TESTS=ON -DGEOMARIS_STRICT_WARNINGS=ON
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Add a focused regression test for any reproduced defect. Keep test checks active in Release and do not use the production implementation as its own oracle. Do not claim hardware or performance results without recording the actual device and method.
