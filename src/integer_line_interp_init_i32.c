#include "geomaris/geomaris_integer_line_interp_step_i32.h"

static bool state_valid(const geomaris_integer_line_interp_state_i32 *state)
{
    if (state == 0 || state->intervals == 0u ||
        state->completed > state->intervals ||
        state->remainder >= state->intervals ||
        state->error >= state->intervals ||
        state->initial_error >= state->intervals ||
        (state->increasing && state->current > state->target) ||
        (!state->increasing && state->current < state->target)) {
        return false;
    }
    if (state->completed == state->intervals &&
        (state->current != state->target || state->error != state->initial_error)) {
        return false;
    }
    return true;
}

bool geomaris_integer_line_interp_init_i32(geomaris_integer_line_interp_state_i32 *state,
                                     int32_t start, int32_t target,
                                     uint32_t intervals,
                                     uint32_t initial_phase)
{
    geomaris_integer_line_interp_state_i32 next;
    int64_t delta = (int64_t)target - (int64_t)start;
    uint64_t magnitude = delta < 0 ? (uint64_t)(-delta) : (uint64_t)delta;
    if (state == 0 || intervals == 0u || initial_phase >= intervals) return false;
    next.target = target;
    next.current = start;
    next.intervals = intervals;
    next.completed = 0u;
    next.base_delta = (uint32_t)(magnitude / intervals);
    next.remainder = (uint32_t)(magnitude % intervals);
    next.error = initial_phase;
    next.initial_error = initial_phase;
    next.increasing = target >= start;
    *state = next;
    return true;
}

geomaris_integer_line_step_result_i32
geomaris_integer_line_interp_step_i32(geomaris_integer_line_interp_state_i32 *state)
{
    uint64_t total;
    uint32_t next_error, movement;
    bool due;
    int64_t next_value;
    if (!state_valid(state)) return GEOMARIS_INTEGER_LINE_STEP_INVALID;
    if (state->completed == state->intervals) return GEOMARIS_INTEGER_LINE_STEP_DONE;
    total = (uint64_t)state->error + state->remainder;
    due = total >= state->intervals;
    next_error = (uint32_t)(due ? total - state->intervals : total);
    if (due && state->base_delta == UINT32_MAX) return GEOMARIS_INTEGER_LINE_STEP_INVALID;
    movement = state->base_delta + (due ? 1u : 0u);
    next_value = (int64_t)state->current +
                 (state->increasing ? (int64_t)movement : -(int64_t)movement);
    if (next_value < INT32_MIN || next_value > INT32_MAX ||
        (state->increasing &&
         (next_value < state->current || next_value > state->target)) ||
        (!state->increasing &&
         (next_value > state->current || next_value < state->target))) {
        return GEOMARIS_INTEGER_LINE_STEP_INVALID;
    }
    if (state->completed + 1u == state->intervals &&
        ((int32_t)next_value != state->target || next_error != state->initial_error)) {
        return GEOMARIS_INTEGER_LINE_STEP_INVALID;
    }
    state->current = (int32_t)next_value;
    state->error = next_error;
    ++state->completed;
    return GEOMARIS_INTEGER_LINE_STEP_ADVANCED;
}
