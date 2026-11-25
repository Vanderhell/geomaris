#ifndef GEOMARIS_INTERNAL_GEOMARIS_INTEGER_LINE_INTERP_STEP_I32_H
#define GEOMARIS_INTERNAL_GEOMARIS_INTEGER_LINE_INTERP_STEP_I32_H
#include <stdbool.h>
#include <stdint.h>

/* Caller-owned state; initialize with init and do not edit its fields. */
typedef struct geomaris_integer_line_interp_state_i32 {
    int32_t target;
    int32_t current;
    uint32_t intervals;
    uint32_t completed;
    uint32_t base_delta;
    uint32_t remainder;
    uint32_t error;
    uint32_t initial_error;
    bool increasing;
} geomaris_integer_line_interp_state_i32;

typedef enum geomaris_integer_line_step_result_i32 {
    GEOMARIS_INTEGER_LINE_STEP_INVALID = -1,
    GEOMARIS_INTEGER_LINE_STEP_DONE = 0,
    GEOMARIS_INTEGER_LINE_STEP_ADVANCED = 1
} geomaris_integer_line_step_result_i32;

/* Initialize caller-owned state for `intervals` moves from start to target.
 * Initial phase must be less than intervals. Failure leaves state unchanged. */
bool geomaris_integer_line_interp_init_i32(geomaris_integer_line_interp_state_i32 *state,
                                     int32_t start, int32_t target,
                                     uint32_t intervals,
                                     uint32_t initial_phase);

/* Advance one integer sample. Caller must initialize state first. */
geomaris_integer_line_step_result_i32
geomaris_integer_line_interp_step_i32(geomaris_integer_line_interp_state_i32 *state);

#endif
