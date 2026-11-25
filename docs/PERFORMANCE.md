# Geomaris performance and memory

## Current product revision

- Per-API cycles and minimum/median/maximum time: **NOT MEASURED**.
- Isolated library flash contribution: **NOT MEASURED**.
- Isolated static RAM: **NOT MEASURED**.
- Stack use: **NOT MEASURED**.
- Current ESP32-S3 API-level validation: **HW NOT VERIFIED**.

## Historical project-level record

A previous whole-test-firmware record reported a 383,504-byte binary and 22,224 bytes of static RAM for the `WHOLE_SKETCH` scope. Those values include the validation harness and runtime and are not isolated Geomaris library measurements. The older `GEOMARIS_ALL48_PASS` marker covered test programs, not an individually identified check for every current public API. These records predate the current product namespace and build layout and are not current-revision hardware verification.

No worst-case timing or memory guarantee is inferred from those results.
