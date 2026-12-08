#include <geomaris/geomaris_integer_line_interp_step_i32.h>
#include <stdint.h>

static int same_state(const geomaris_integer_line_interp_state_i32 *a,
                      const geomaris_integer_line_interp_state_i32 *b)
{
    return a->target == b->target && a->current == b->current &&
           a->completed == b->completed && a->base_delta == b->base_delta &&
           a->remainder == b->remainder && a->error == b->error &&
           a->initial_error == b->initial_error && a->increasing == b->increasing;
}

static uint32_t next_random(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static int check_line(int32_t start, int32_t target, uint32_t intervals,
                      uint32_t phase)
{
    geomaris_integer_line_interp_state_i32 state;
    uint32_t i;
    uint64_t distance = start <= target
        ? (uint64_t)((int64_t)target - start)
        : (uint64_t)((int64_t)start - target);
    int64_t expected;
    if (!geomaris_integer_line_interp_init_i32(&state, start, target, intervals, phase)) return 1;
    if (state.current != start || state.completed != 0u) return 1;
    for (i = 1u; i <= intervals; ++i) {
        if (geomaris_integer_line_interp_step_i32(&state) != GEOMARIS_INTEGER_LINE_STEP_ADVANCED) return 2;
        expected = (int64_t)start +
            (target >= start ? 1 : -1) * (int64_t)(((uint64_t)i * distance + phase) / intervals);
        if (state.current != expected || state.completed != i) return 3;
    }
    if (state.current != target || state.error != phase) return 4;
    if (geomaris_integer_line_interp_step_i32(&state) != GEOMARIS_INTEGER_LINE_STEP_DONE) return 5;
    return 0;
}

int main(void)
{
    int32_t start, target;
    uint32_t intervals, phase;
    geomaris_integer_line_interp_state_i32 state, before;
    uint32_t random_state = UINT32_C(0x2076A51D), trial;
    if (!geomaris_integer_line_interp_init_i32(&state, -2, 5, 7u, 3u)) return 1;
    before = state;
    if (geomaris_integer_line_interp_init_i32(&state, 0, 1, 0u, 0u)) return 1;
    if (!same_state(&state, &before)) return 2;
    if (geomaris_integer_line_interp_init_i32(&state, 0, 1, 3u, 3u)) return 3;
    if (!same_state(&state, &before)) return 4;
    state.error = state.intervals;
    before = state;
    if (geomaris_integer_line_interp_step_i32(&state) != GEOMARIS_INTEGER_LINE_STEP_INVALID) return 5;
    if (!same_state(&state, &before)) return 6;
    if (geomaris_integer_line_interp_step_i32(0) != GEOMARIS_INTEGER_LINE_STEP_INVALID) return 7;
    for (start = -8; start <= 8; ++start) {
        for (target = -8; target <= 8; ++target) {
            for (intervals = 1u; intervals <= 24u; ++intervals) {
                for (phase = 0u; phase < intervals; ++phase) {
                    if (check_line(start, target, intervals, phase) != 0) return 5;
                }
            }
        }
    }
    if (check_line(INT32_MIN, INT32_MAX, 2u, 0u) != 0) return 6;
    if (check_line(INT32_MIN, INT32_MAX, 2u, 1u) != 0) return 7;
    if (check_line(INT32_MAX, INT32_MIN, 2u, 0u) != 0) return 8;
    if (check_line(7, 7, 5u, 4u) != 0) return 9;
    if (check_line(-1000000, 1000000, 100000u, 77777u) != 0) return 10;
    if (!geomaris_integer_line_interp_init_i32(&state, INT32_MIN, INT32_MAX,
                                        UINT32_MAX - 1u, UINT32_MAX - 2u)) return 11;
    if (geomaris_integer_line_interp_step_i32(&state) != GEOMARIS_INTEGER_LINE_STEP_ADVANCED ||
        state.current != INT32_MIN + 2 || state.error != 0u) return 12;
    for (trial = 0u; trial < 20000u; ++trial) {
        int32_t random_start = (int32_t)((int64_t)next_random(&random_state) - INT64_C(2147483648));
        int32_t random_target = (int32_t)((int64_t)next_random(&random_state) - INT64_C(2147483648));
        uint32_t random_intervals = 1u + next_random(&random_state) % 257u;
        uint32_t random_phase = next_random(&random_state) % random_intervals;
        if (check_line(random_start, random_target, random_intervals, random_phase) != 0) return 13;
    }
    return 0;
}
