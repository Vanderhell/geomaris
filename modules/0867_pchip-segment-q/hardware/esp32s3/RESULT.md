# ESP32-S3 result: rm_pchip_segment_q

## Status and purpose

**SPECIALIZED**; isolated research implementation. Evaluates the middle segment of a uniform four-sample window using shape-preserving cubic interpolation.

**Category:** monotone calibration / smooth fixed-point curve segment.

## Contract exercised

For int16 Q15 samples `y0..y3` and `t` in [0,65536], derive each inner tangent as zero when adjacent secants are zero or differ in sign; otherwise compute the harmonic mean `2*a*b/(a+b)` rounded nearest-even. Evaluate the Hermite cubic using retained Q16 precision through three nearest-even Horner reductions and one final Q15 conversion. Invalid fraction or null output fails without modifying output. Rounding a harmonic mean with a negative denominator required normalizing its sign first.

## Device and test evidence

- RoundMath ESP32-S3 Dongle v0.2, COM36, Xtensa LX7 at 240 MHz; Arduino ESP32 core 3.3.10; corrected firmware compiled, flashed, and verified.
- **282,148** corrected-device outputs matched an independent Python fixed-point integer oracle: four dense full sweeps over every `t` from 0 through 65536, plus 20,000 seeded full-width sample/fraction cases. A separate exact Python `Fraction` ideal-cubic check found maximum rounded error **0 LSB** over this device set.
- Dense sweeps covered rising full-range samples, descending full-range samples, a constant middle segment, and a wide increasing segment. Monotonicity, endpoint reproduction, and bounds between `y1` and `y2` held throughout.
- Device testing found a real defect: the original signed division rounded a negative harmonic mean incorrectly when its denominator was negative. The corrected implementation normalizes the denominator sign before ties-to-even rounding. Added regression vector `(-3468,-25253,-30053,6286,t=33939) -> -28729`; the pre-fix result was -28728. The earlier first mismatch also exposed an independent Python oracle sign bug; that oracle was fixed before the full corrected rerun.
- Startup rejected `t=65537` and null output; failure preserved sentinel.
- Strict GCC host test passed **10,485,920** dense sweep calls and **200,000** seeded cases after the fix; maximum ideal-cubic error was **1 LSB**, with zero monotonic transitions and zero out-of-range outputs. ASan/UBSan unavailable because MinGW runtime libraries are absent.
- Stateless; long-run state testing does not apply.

## Measured cost

- ESP32-S3 averaged **1,493 cycles/call** (~6.22 µs at 240 MHz) over 10,000 calls using extreme int16 samples and varying fractions.
- Xtensa GCC `-Os`: `.text` **582 B**, literal data **4 B**, `.data`/`.bss` **0 B**. Stack: function 64 B, tangent helper 32 B, division helper 48 B. No heap or mutable state.
- Corrected complete Arduino image: **310,556 B** flash; globals **22,184 B**; **352,636 B** free heap. Totals include Arduino runtime and serial harness.
- Existing host benchmark: 5M calls took 0.241 s on Windows x64 GCC `-O2`; this does not predict target timing.

## Embedded usefulness

**Useful when:** a uniform calibration table or actuator ramp needs a smooth middle segment with shape-preserving tangent selection and the four adjacent samples are available.

**Not useful when:** linear interpolation suffices; the grid is nonuniform; tangents are already provided (candidate #866); a full table-level PCHIP with precomputed coefficients better amortizes work; or target cycle/ROM budget cannot afford cubic evaluation. Floating point may be simpler on hardware with suitable support.

## Alternatives, redundancy and limitations

#866 accepts caller-provided tangents and does not derive them. This candidate derives local uniform-grid PCHIP tangents from four samples, so it is distinct. Only the middle segment is evaluated; endpoint treatment and nonuniform spacing are not defined. Tangents are rounded before curve evaluation, and fixed-point evaluation can differ from the ideal curve by up to one LSB.
