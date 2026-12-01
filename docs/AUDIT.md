# Geomaris audit register

## Scope and verified status

- Public callable API: **79 functions**. There are also three public value-type headers.
- Direct test call inventory: **79/79** callable declarations are invoked by CTest-wired sources. Direct calls are not proof of exhaustive semantic coverage.
- Prior source test preservation: all 72 archived root/excluded test programs mapped to current sources; 71 bodies are identical after namespace/include normalization, and the matrix scaling test was extended with the confirmed Release regression. A direct-coverage test and whole-object link test were added.
- Production translation units: 94, including private support implementations.
- Original module archive: 80 packages and 313 files, retained under `tests/oracle/legacy_modules/`. These legacy package programs are not registered as CTest; current direct tests remain in `tests/` and `tests/excluded/`.
- Public namespace: `geomaris_`; public headers are installed from `include/geomaris/`. Shared support headers live under `src/internal/geomaris_internal/` and are not installed.
- Normalized source-body comparison against the prior revision: 78/79 API bodies unchanged after symbol/include normalization. The single body change is `matrix3_scale_q`, documented below; an extra transitively exposed triangle API was also mapped.
- Host matrix: GCC Debug/Release 154/154 each; Clang Debug/Release 154/154 each; MSVC Debug/Release 148/148 each (six optional wide-integer tests unavailable on MSVC).
- Installed CMake package consumer: GCC Release, 1/1 PASS.
- GCC ASan/UBSan and Clang sanitizers: NOT RUN because the local runtimes were unavailable; the exact-commit Actions run 45689194975 was blocked before job start by GitHub account billing/spending-limit policy, so remote tests are NOT RUN.
- Current ESP32-S3 validation and per-API performance/memory measurement: **HW NOT VERIFIED / NOT MEASURED**.

## Confirmed defects and corrections

1. **MSVC Release signed scaling:** `matrix3_scale_q` failed the reproducer `value = INT16_MIN`, `factor_q = 1`, `frac_bits = 1`; it rejected the representable nearest-even result `-16384` after the previous unsigned-magnitude/sign path yielded an invalid positive intermediate in optimized Release. The implementation now divides the signed product by the positive power-of-two denominator and rounds from the signed remainder. `tests/matrix3_scale_q_test_scale.c` contains the exact regression plus exhaustive int16 values and deterministic cases.
2. **Missing checked subtraction implementation:** `affine2_inverse_q` and `world_to_local2_q` referenced a helper declared but not defined in the library, causing unresolved symbols when those APIs were linked. A private C99 checked-subtraction helper now verifies limits before subtracting. Direct failure-preservation cases and the whole-object link test cover this dependency.
3. **MSVC test target names:** the initial imported CMake target names exceeded Windows linker path limits and caused `LNK1104`. Product test target names now use short deterministic hashes; Debug and Release suites pass.

## Remaining work

- Run ASan and UBSan in an environment with supported runtimes; do not count missing runtime as a pass.
- Review the mathematical contract, edge cases, and oracle independence of every API; current direct-call coverage is not a complete semantic audit.
- Reconcile the preserved 80-package legacy archive against the successful research-candidate inventory; source relocation alone does not establish ownership or oracle execution against the current product implementation.
- Complete current ESP32-S3 validation and performance/memory measurement when authorized hardware is available.
- Complete combined integration with all retained libraries, remote Actions validation, metadata review, and release acceptance.

## Product naming migration

The line-side and vector-normalization public APIs now use product names without research-state suffixes. The line-side source previously defined both the experiment entry point and the already-used `geomaris_line_side_i32` support symbol with identical bodies; after migration these names converged, so the duplicate wrapper was removed and the existing shared implementation symbol remains. MSVC Debug and Release validation each passed all 150 registered tests. No mathematical implementation was changed.
