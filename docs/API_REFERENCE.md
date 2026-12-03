# Geomaris API reference

This reference lists **79 callable declarations** in `include/geomaris/`. Representation headers define public types and are not counted as callable APIs. A direct-test entry means a registered CTest source invokes the public symbol; it is not proof of exhaustive semantic coverage.

## `geomaris_aabb2_distance2_i32`

- Header: `include/geomaris/geomaris_aabb2_distance2_i32.h`
- Declaration: `bool geomaris_aabb2_distance2_i32(int32_t a_min_x, int32_t a_min_y, int32_t a_max_x, int32_t a_max_y, int32_t b_min_x, int32_t b_min_y, int32_t b_max_x, int32_t b_max_y, uint64_t *out);`
- Header contract: Exact squared minimum Euclidean distance between two closed int32 AABBs. Invalid bounds, null output, or uint64 overflow fail without writing.
- Implementation: `src/aabb2_distance2_i32.c`
- Direct CTest call sites: `tests/aabb2_distance2_i32_test_c.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_aabb2_union_i32`

- Header: `include/geomaris/geomaris_aabb2_union_i32.h`
- Declaration: `bool geomaris_aabb2_union_i32(int32_t a_min_x, int32_t a_min_y, int32_t a_max_x, int32_t a_max_y, int32_t b_min_x, int32_t b_min_y, int32_t b_max_x, int32_t b_max_y, int32_t out[4]);`
- Header contract: Union of two valid closed AABBs. Invalid bounds or null output => false, with output unchanged. Output order is min_x,min_y,max_x,max_y.
- Implementation: `src/aabb2_union_i32.c`
- Direct CTest call sites: `tests/aabb2_union_i32_test_c.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_aabb3_distance2_i32`

- Header: `include/geomaris/geomaris_aabb3_distance2_i32.h`
- Declaration: `bool geomaris_aabb3_distance2_i32(int32_t ax0,int32_t ay0,int32_t az0,int32_t ax1,int32_t ay1,int32_t az1, int32_t bx0,int32_t by0,int32_t bz0,int32_t bx1,int32_t by1,int32_t bz1, uint64_t *out);`
- Header contract: No complete adjacent contract is stated; ranges, rounding, aliasing, and failure details must not be inferred from the symbol name.
- Implementation: `src/aabb3_distance2_i32.c`
- Direct CTest call sites: `tests/aabb3_distance2_i32_test_c.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_aabb3_union_i32`

- Header: `include/geomaris/geomaris_aabb3_union_i32.h`
- Declaration: `bool geomaris_aabb3_union_i32(int32_t a0,int32_t a1,int32_t a2,int32_t a3,int32_t a4,int32_t a5, int32_t b0,int32_t b1,int32_t b2,int32_t b3,int32_t b4,int32_t b5, int32_t out[6]);`
- Header contract: Output order min_x,min_y,min_z,max_x,max_y,max_z. Invalid inputs or null output return false without writes.
- Implementation: `src/aabb3_union_i32.c`
- Direct CTest call sites: `tests/aabb3_union_i32_test_c.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_affine2_compose_q`

- Header: `include/geomaris/geomaris_affine2_compose_q.h`
- Declaration: `bool geomaris_affine2_compose_q(const geomaris_matrix2_q *outer_matrix, const int32_t outer_translation[2], const geomaris_matrix2_q *inner_matrix, const int32_t inner_translation[2], unsigned fractional_bits, geomaris_matrix2_q *output_matrix, int32_t output_translation[2]);`
- Header contract: No complete adjacent contract is stated; ranges, rounding, aliasing, and failure details must not be inferred from the symbol name.
- Implementation: `src/affine2_compose_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`, `tests/triangle_centroid_i32_test.c`
- Validation: 100,000 fixed-seed full-width coordinate tuples against an independent int64 nearest-third reference; endpoint combinations, null/aliased pointer rejection, output preservation, and vertex-range invariants. GCC Debug/Release targeted CTest PASS.
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_affine2_inverse_q`

- Header: `include/geomaris/geomaris_affine2_inverse_q.h`
- Declaration: `bool geomaris_affine2_inverse_q(const geomaris_matrix2_q *input, unsigned fractional_bits, geomaris_matrix2_q *inverse);`
- Header contract: No complete adjacent contract is stated; ranges, rounding, aliasing, and failure details must not be inferred from the symbol name.
- Implementation: `src/affine2_inverse_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_along_track_progress_q`

- Header: `include/geomaris/geomaris_along_track_progress_q.h`
- Declaration: `bool geomaris_along_track_progress_q(int16_t ax, int16_t ay, int16_t bx, int16_t by, int16_t px, int16_t py, int32_t *out);`
- Header contract: Signed projection of P-A onto directed line A->B. Inputs are raw Q15 int16; result is signed raw Q15 int32, nearest-even. False on A==B or null output; failure preserves *out. Positive means forward along A->B.
- Implementation: `src/along_track_progress_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_angle_distance_q`

- Header: `include/geomaris/geomaris_angle_distance_q.h`
- Declaration: `bool geomaris_angle_distance_q(int32_t a_q16, int32_t b_q16, uint32_t *distance_q16);`
- Header contract: Return shortest unsigned distance on the discrete Q16.16 radian circle (period 411775 raw codes). Inputs may be any int32_t raw codes.
- Implementation: `src/angle_distance_q.c`
- Direct CTest call sites: `tests/angle_distance_q_driver.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_annulus_contains_q`

- Header: `include/geomaris/geomaris_annulus_contains_q.h`
- Declaration: `bool geomaris_annulus_contains_q(int16_t x_q8_8, int16_t y_q8_8, int16_t center_x_q8_8, int16_t center_y_q8_8, uint16_t inner_radius_q8_8, uint16_t outer_radius_q8_8);`
- Header contract: Exact inclusive 2D annulus membership for coordinates/radii in Q8.8. Invalid radii (inner > outer) return false.
- Implementation: `src/annulus_contains_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_approx_segment_count_u32`

- Header: `include/geomaris/geomaris_approx_segment_count_u32.h`
- Declaration: `bool geomaris_approx_segment_count_u32(const int32_t *samples, uint32_t count, uint32_t tolerance_q, uint16_t *segment_count);`
- Header contract: Return the fewest linear segments approximating uniformly spaced samples whose exact sampled absolute residual is at most tolerance_q. Count is 2..256. Output is unchanged on invalid input.
- Implementation: `src/approx_segment_count_u32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_approx_segment_slope_q`

- Header: `include/geomaris/geomaris_approx_segment_slope_q.h`
- Declaration: `bool geomaris_approx_segment_slope_q(int32_t x0, int32_t y0, int32_t x1, int32_t y1, unsigned fractional_bits, int32_t *slope_q);`
- Header contract: Return (y1-y0)/(x1-x0) in signed Q(fractional_bits), nearest-even. Reject zero dx, f>31 or an unrepresentable result; failure preserves output.
- Implementation: `src/approx_segment_slope_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_approx_split_point_u32`

- Header: `include/geomaris/geomaris_approx_split_point_u32.h`
- Declaration: `bool geomaris_approx_split_point_u32(const int32_t *samples, uint32_t count, uint32_t *split_index);`
- Header contract: Choose the lowest interior index minimizing maximum exact sampled absolute error for two endpoint-linear segments. Count is 3..256, uniformly spaced.
- Implementation: `src/approx_split_point_u32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_area2_signed_i32`

- Header: `include/geomaris/geomaris_area2_signed_i32.h`
- Declaration: `bool geomaris_area2_signed_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by, int32_t cx,int32_t cy,geomaris_signed_area2_i32 *area);`
- Header contract: Exact signed doubled area determinant of three int32-coordinate points. sign is -1/0/+1; magnitude is absolute twice-area. Null output fails and preserves the output object.
- Implementation: `src/area2_signed_i32.c`
- Direct CTest call sites: `tests/area2_signed_i32_test_c.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_barycentric_interp_triangle_q`

- Header: `include/geomaris/geomaris_barycentric_interp_triangle_q.h`
- Declaration: `bool geomaris_barycentric_interp_triangle_q( int16_t ax, int16_t ay, int16_t value_a_q15, int16_t bx, int16_t by, int16_t value_b_q15, int16_t cx, int16_t cy, int16_t value_c_q15, int16_t px, int16_t py, int16_t *value_q15);`
- Header contract: No complete adjacent contract is stated; ranges, rounding, aliasing, and failure details must not be inferred from the symbol name.
- Implementation: `src/barycentric_interp_triangle_q.c`
- Direct CTest call sites: `tests/barycentric_interp_triangle_q_test_barycentric.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_binary_bbox_update_i32`

- Header: `include/geomaris/geomaris_binary_bbox_update_i32.h`
- Declaration: `bool geomaris_binary_bbox_update_i32(geomaris_bbox_accumulator2_i32 *state, int32_t x, int32_t y);`
- Header contract: Zero-initialize state, then include each streamed point. Invalid state/null preserves it.
- Implementation: `src/binary_bbox_update_i32.c`
- Direct CTest call sites: `tests/binary_bbox_update_i32_test_rm_binary_bbox_update_i32.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_capsule_contains2_i32`

- Header: `include/geomaris/geomaris_capsule_contains2_i32.h`
- Declaration: `bool geomaris_capsule_contains2_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by, int32_t px,int32_t py,uint32_t r);`
- Header contract: Closed capsule: segment A..B swept by a disk of radius r.
- Implementation: `src/capsule_contains2_i32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_capsule_overlap2_i32`

- Header: `include/geomaris/geomaris_capsule_overlap2_i32.h`
- Declaration: `bool geomaris_capsule_overlap2_i32(int32_t ax0,int32_t ay0,int32_t ax1,int32_t ay1,uint32_t ar, int32_t bx0,int32_t by0,int32_t bx1,int32_t by1,uint32_t br);`
- Header contract: Closed capsules defined by two segment endpoints and a uint32 radius.
- Implementation: `src/capsule_overlap2_i32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_classify_manhattan_small_i32`

- Header: `include/geomaris/geomaris_classify_manhattan_small_i32.h`
- Declaration: `bool geomaris_classify_manhattan_small_i32( const int32_t *sample, const int32_t *centers, uint8_t center_count, uint8_t dimension, uint8_t *class_index);`
- Header contract: Select the nearest row-major int32 centroid by exact Manhattan distance. Counts and dimension must be in 1..8. Equal distances choose the lowest centroid index. False on invalid arguments and preserve *class_index.
- Implementation: `src/classify_manhattan_small_i32.c`
- Direct CTest call sites: `tests/classify_manhattan_small_i32_manhattan_cli.c`, `tests/classify_manhattan_small_i32_test_api_contract.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_coplanar4_i32`

- Header: `include/geomaris/geomaris_coplanar4_i32.h`
- Declaration: `bool geomaris_coplanar4_i32(int32_t ax,int32_t ay,int32_t az, int32_t bx,int32_t by,int32_t bz, int32_t cx,int32_t cy,int32_t cz, int32_t dx,int32_t dy,int32_t dz);`
- Header contract: True iff the four 3D integer points lie in one plane. Degenerate triples (including duplicates) define a zero-volume set and return true.
- Implementation: `src/coplanar4_i32.c`
- Direct CTest call sites: `tests/coplanar4_i32_test_c.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_cross_track_error_q`

- Header: `include/geomaris/geomaris_cross_track_error_q.h`
- Declaration: `bool geomaris_cross_track_error_q(int16_t ax, int16_t ay, int16_t bx, int16_t by, int16_t px, int16_t py, int32_t *out);`
- Header contract: Signed perpendicular distance of point P from directed infinite line A->B. Coordinates are raw signed Q15 int16 values; output is signed raw Q15 in int32, rounded to nearest-even. False on degenerate A==B or null output; failure preserves *out. Positive means P is left of A->B.
- Implementation: `src/cross_track_error_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_feasible_intersection_i32`

- Header: `include/geomaris/geomaris_feasible_intersection_i32.h`
- Declaration: `bool geomaris_feasible_intersection_i32(int32_t a_lower, int32_t a_upper, int32_t b_lower, int32_t b_upper, int32_t *out_lower, int32_t *out_upper);`
- Header contract: Public declaration; see the API reference for current contract and validation status.
- Implementation: `src/feasible_intersection_i32.c`
- Direct CTest call sites: `tests/feasible_intersection_i32_test_feasible_intersection_i32.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_geo_bbox_contains_q`

- Header: `include/geomaris/geomaris_geo_bbox_contains_q.h`
- Declaration: `bool geomaris_geo_bbox_contains_q(int32_t latitude_q16_16, int32_t longitude_q16_16, int32_t south_q16_16, int32_t north_q16_16, int32_t west_q16_16, int32_t east_q16_16);`
- Header contract: Inclusive Q16.16 degree geographic box test. Longitudes are normalized modulo 360 degrees; west > east after normalization crosses the antimeridian. Equal west/east bounds denote one meridian. Invalid latitude bounds fail.
- Implementation: `src/geo_bbox_contains_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_geo_bbox_overlap_q`

- Header: `include/geomaris/geomaris_geo_bbox_overlap_q.h`
- Declaration: `bool geomaris_geo_bbox_overlap_q(int32_t a_south_q16_16, int32_t a_north_q16_16, int32_t a_west_q16_16, int32_t a_east_q16_16, int32_t b_south_q16_16, int32_t b_north_q16_16, int32_t b_west_q16_16, int32_t b_east_q16_16);`
- Header contract: Inclusive Q16.16 geographic box overlap. Longitudes normalize to [-180,180); west > east crosses antimeridian. Invalid latitude bounds fail.
- Implementation: `src/geo_bbox_overlap_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_geo_delta_lat_q`

- Header: `include/geomaris/geomaris_geo_delta_lat_q.h`
- Declaration: `bool geomaris_geo_delta_lat_q(int32_t from_lat_q16_16, int32_t to_lat_q16_16, int32_t *delta_lat_q16_16);`
- Header contract: Exact north-positive delta (to - from) for valid Q16.16 latitude degrees. Invalid latitude or null output fails without modifying output.
- Implementation: `src/geo_delta_lat_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_geo_delta_lon_q`

- Header: `include/geomaris/geomaris_geo_delta_lon_q.h`
- Declaration: `int32_t geomaris_geo_delta_lon_q(int32_t from_lon_q16_16, int32_t to_lon_q16_16);`
- Header contract: Shortest east-positive longitude delta in Q16.16 degrees, [-180,180). Any int32 longitude codes are accepted; antipode maps to -180 degrees.
- Implementation: `src/geo_delta_lon_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_geo_lon_wrap_q`

- Header: `include/geomaris/geomaris_geo_lon_wrap_q.h`
- Declaration: `int32_t geomaris_geo_lon_wrap_q(int32_t longitude_degrees_q16_16);`
- Header contract: Normalize signed east-positive Q16.16 degrees to [-180, 180).
- Implementation: `src/geo_lon_wrap_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_heading_pitch_from_vec3_q`

- Header: `include/geomaris/geomaris_heading_pitch_from_vec3_q.h`
- Declaration: `bool geomaris_heading_pitch_from_vec3_q(const int32_t vector_q1_30[3], uint32_t *heading_turns_q0_32, int32_t *pitch_turns_q0_32);`
- Header contract: Q1.30 vector -> heading Q0.32 turns CCW from +X and signed pitch turns.
- Implementation: `src/heading_pitch_from_vec3_q.c`
- Direct CTest call sites: `tests/heading_pitch_from_vec3_q_driver.c`, `tests/heading_pitch_from_vec3_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_incircle2_exact_i32`

- Header: `include/geomaris/geomaris_incircle2_exact_i32.h`
- Declaration: `bool geomaris_incircle2_exact_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by, int32_t cx,int32_t cy,int32_t dx,int32_t dy, int8_t *position);`
- Header contract: Exact in-circle determinant sign for int32 points A,B,C and query D. False for null output or collinear A,B,C; failure preserves *position. For CCW ABC: +1 inside, 0 cocircular, -1 outside; sign reverses for CW.
- Implementation: `src/incircle2_exact_i32.c`
- Direct CTest call sites: `tests/incircle2_exact_i32_test_c.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_integer_line_interp_init_i32`

- Header: `include/geomaris/geomaris_integer_line_interp_step_i32.h`
- Declaration: `bool geomaris_integer_line_interp_init_i32(geomaris_integer_line_interp_state_i32 *state, int32_t start, int32_t target, uint32_t intervals, uint32_t initial_phase);`
- Header contract: Initialize caller-owned state for `intervals` moves from start to target. Initial phase must be less than intervals. Failure leaves state unchanged.
- Implementation: `src/integer_line_interp_init_i32.c`
- Direct CTest call sites: `tests/integer_line_interp_step_i32_test_step.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_integer_line_interp_step_i32`

- Header: `include/geomaris/geomaris_integer_line_interp_step_i32.h`
- Declaration: `geomaris_integer_line_interp_step_i32(geomaris_integer_line_interp_state_i32 *state);`
- Header contract: Advance one integer sample. Caller must initialize state first.
- Implementation: `src/integer_line_interp_init_i32.c`
- Direct CTest call sites: `tests/integer_line_interp_step_i32_test_step.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_lens_radial_r2_q`

- Header: `include/geomaris/geomaris_lens_radial_r2_q.h`
- Declaration: `bool geomaris_lens_radial_r2_q(int32_t x_q1_30, int32_t y_q1_30, uint64_t *r2_q2_60);`
- Header contract: Exact x^2+y^2 for normalized Q1.30 coordinates in [-1,+1]. The result is raw unsigned Q2.60. False for null output or out-of-domain inputs; failure preserves *r2_q2_60.
- Implementation: `src/lens_radial_r2_q.c`
- Direct CTest call sites: `tests/lens_radial_r2_q_test_implementation.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_line_side_i32`

- Header: `include/geomaris/geomaris_line_side_i32.h`
- Declaration: `bool geomaris_line_side_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by, int32_t px,int32_t py,int8_t *side);`
- Header contract: Exact side of directed line A->B: +1 left, -1 right, 0 collinear. Degenerate A==B returns false and preserves side.
- Implementation: `src/line_side_i32.c`
- Direct CTest call sites: `tests/line_side_i32_test_line_side.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_lut_linear_error_i32`

- Header: `include/geomaris/geomaris_lut_linear_error_i32.h`
- Declaration: `bool geomaris_lut_linear_error_i32(const int32_t *samples, uint32_t count, uint64_t *numerator);`
- Header contract: Max absolute sample deviation from endpoint line, numerator/(count-1). count 2..65536, uniformly spaced sample positions; output on success only.
- Implementation: `src/lut_linear_error_i32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`, `tests/geomaris_lut_linear_error_i32_differential.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_lut_merge_segments_u32`

- Header: `include/geomaris/geomaris_lut_merge_segments_u32.h`
- Declaration: `bool geomaris_lut_merge_segments_u32(const uint32_t *x, const uint32_t *y, uint32_t count, uint32_t *indices, uint32_t capacity, uint32_t *written);`
- Header contract: Exact collinear knot removal. Strictly increasing x in 0..65535. Output index array must not overlap x, y or written.
- Implementation: `src/lut_merge_segments_u32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_lut_reduce_points_u32`

- Header: `include/geomaris/geomaris_lut_reduce_points_u32.h`
- Declaration: `bool geomaris_lut_reduce_points_u32(const uint32_t *values, uint32_t count, uint32_t *indices, uint32_t capacity, uint32_t *written);`
- Header contract: Uniform x positions, keep endpoints and every change of adjacent slope. Output indices must be disjoint from values and written count.
- Implementation: `src/lut_reduce_points_u32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_matrix2_condition_hint_q`

- Header: `include/geomaris/geomaris_matrix2_condition_hint_q.h`
- Declaration: `bool geomaris_matrix2_condition_hint_q(const geomaris_matrix2_q *matrix, uint16_t *hint_q16);`
- Header contract: Return Q16 round-even(|det(Aq)| / ||Aq||_F^2), where Aq is max-normalized Q15.
- Implementation: `src/matrix2_condition_hint_q.c`
- Direct CTest call sites: `tests/matrix2_condition_hint_q_test_condition_hint.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_matrix2_is_singular_q`

- Header: `include/geomaris/geomaris_matrix2_is_singular_q.h`
- Declaration: `bool geomaris_matrix2_is_singular_q(const geomaris_matrix2_q *matrix, bool *is_singular);`
- Header contract: Public declaration; see the API reference for current contract and validation status.
- Implementation: `src/matrix2_is_singular_q.c`
- Direct CTest call sites: `tests/matrix2_is_singular_q_test_singular.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_matrix2_scale_q`

- Header: `include/geomaris/geomaris_matrix2_scale_q.h`
- Declaration: `bool geomaris_matrix2_scale_q(const geomaris_matrix2_q *input, int32_t factor_q, uint8_t frac_bits, geomaris_matrix2_q *result);`
- Header contract: Multiply each element by signed factor_q / 2^frac_bits, nearest-even.
- Implementation: `src/matrix2_scale_q.c`
- Direct CTest call sites: `tests/matrix2_scale_q_test_scale.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_matrix2_solve_q`

- Header: `include/geomaris/geomaris_matrix2_solve_q.h`
- Declaration: `bool geomaris_matrix2_solve_q(const geomaris_matrix2_q *matrix, int32_t rhs_x_q15, int32_t rhs_y_q15, int32_t *solution_x_q15, int32_t *solution_y_q15);`
- Header contract: Solve a Q15 2x2 system; inputs must be signed 16-bit raw Q15 values.
- Implementation: `src/matrix2_solve_q.c`
- Direct CTest call sites: `tests/matrix2_solve_q_test_solve.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_matrix3_det_q`

- Header: `include/geomaris/geomaris_matrix3_det_q.h`
- Declaration: `bool geomaris_matrix3_det_q(const geomaris_matrix3_q15 *matrix, int64_t *determinant_q45);`
- Header contract: Row-major 3x3 Q15 matrix; determinant is returned as exact raw Q45.
- Implementation: `src/matrix3_det_q.c`
- Direct CTest call sites: `tests/matrix3_det_q_test_det.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_matrix3_mul_q`

- Header: `include/geomaris/geomaris_matrix3_mul_q.h`
- Declaration: `bool geomaris_matrix3_mul_q(const geomaris_matrix3_q15 *left, const geomaris_matrix3_q15 *right, geomaris_matrix3_q15 *result);`
- Header contract: Row-major signed Q15 matrix product; nearest-even rescaling to Q15.
- Implementation: `src/matrix3_mul_q.c`
- Direct CTest call sites: `tests/matrix3_mul_q_test_mul.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_matrix3_scale_q`

- Header: `include/geomaris/geomaris_matrix3_scale_q.h`
- Declaration: `bool geomaris_matrix3_scale_q(const geomaris_matrix3_q15 *input, int32_t factor_q, uint8_t frac_bits, geomaris_matrix3_q15 *result);`
- Header contract: Scale each signed Q15 raw element by factor_q / 2^frac_bits, nearest-even.
- Implementation: `src/matrix3_scale_q.c`
- Direct CTest call sites: `tests/matrix3_scale_q_test_scale.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_matrix3_transpose_q`

- Header: `include/geomaris/geomaris_matrix3_transpose_q.h`
- Declaration: `bool geomaris_matrix3_transpose_q(const geomaris_matrix3_q15 *input, geomaris_matrix3_q15 *result);`
- Header contract: No complete adjacent contract is stated; ranges, rounding, aliasing, and failure details must not be inferred from the symbol name.
- Implementation: `src/matrix3_transpose_q.c`
- Direct CTest call sites: `tests/matrix3_transpose_q_test_transpose.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_matrix3_vector_q`

- Header: `include/geomaris/geomaris_matrix3_vector_q.h`
- Declaration: `bool geomaris_matrix3_vector_q(const geomaris_matrix3_q15 *matrix, const int16_t vector_q15[3], int32_t result_q15[3]);`
- Header contract: Multiply a Q15 3x3 matrix by a Q15 vector; output is widened Q15 int32.
- Implementation: `src/matrix3_vector_q.c`
- Direct CTest call sites: `tests/matrix3_mul_q_test_mul.c`, `tests/matrix3_vector_q_test_matrix_vector.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_nearest_diagonal2_i32`

- Header: `include/geomaris/geomaris_nearest_diagonal2_i32.h`
- Declaration: `bool geomaris_nearest_diagonal2_i32(int32_t dx, int32_t dy, uint8_t *out);`
- Header contract: Select nearest of NE,NW,SW,SE (codes 0..3 CCW). Cardinal-axis ties choose the next diagonal counterclockwise. Zero vector fails, preserving *out.
- Implementation: `src/nearest_diagonal2_i32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_q_normalize_vector2`

- Header: `include/geomaris/geomaris_normalize_vector2.h`
- Declaration: `bool geomaris_q_normalize_vector2(int32_t x,int32_t y,int32_t *x_q15,int32_t *y_q15);`
- Header contract: Normalize direction to signed Q15 raw values scaled by 32768.
- Implementation: `src/q_normalize_vector2.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_q_normalize_vector3`

- Header: `include/geomaris/geomaris_normalize_vector3.h`
- Declaration: `bool geomaris_q_normalize_vector3(int32_t x,int32_t y,int32_t z,int32_t *x_q15,int32_t *y_q15,int32_t *z_q15);`
- Verified contract: Normalize an int32 3D vector to Q15 components (`component * 32768 / Euclidean norm`) using the existing nearest-even integer division helper and an integer-rounded norm. A zero vector, NULL output, or aliased output pointers fails before writing. Each component was within 0.501 raw Q15 codes of the independent long-double reference across the registered corpus; this is measured corpus accuracy, not a proven global bound. Nonzero inputs across the full int32 range were exercised, but complete exhaustive int32-domain validation is impossible.
- Implementation: `src/q_normalize_vector3.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`, `tests/q_normalize_vector3_differential.c` (16,777,216 small-domain vectors, 343 boundary triples, 100,000 deterministic full-range vectors, failure preservation).
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_orient2_exact_i32`

- Header: `include/geomaris/geomaris_orient2_exact_i32.h`
- Declaration: `int8_t geomaris_orient2_exact_i32(int32_t ax, int32_t ay, int32_t bx, int32_t by, int32_t cx, int32_t cy);`
- Header contract: Exact sign of (B-A) x (C-A) over the full int32 coordinate domain. Returns +1 for counter-clockwise, -1 for clockwise, and 0 for collinear, including duplicate points.
- Implementation: `src/orient2_exact_i32.c`
- Direct CTest call sites: `tests/orient2_exact_i32_test_c.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_orientation_error_vec3_q`

- Header: `include/geomaris/geomaris_orientation_error_vec3_q.h`
- Declaration: `bool geomaris_orientation_error_vec3_q(const int32_t current_q1_30[4], const int32_t target_q1_30[4], int32_t error_rad_q16_16[3]);`
- Header contract: World-frame shortest rotation vector, Q16.16 radians. Quaternions are scalar-first Q1.30 body-to-world orientations; error = target*conj(current).
- Implementation: `src/orientation_error_vec3_q.c`
- Direct CTest call sites: `tests/orientation_error_vec3_q_driver.c`, `tests/orientation_error_vec3_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_pchip_segment_q`

- Header: `include/geomaris/geomaris_pchip_segment_q.h`
- Declaration: `bool geomaris_pchip_segment_q(int16_t y0, int16_t y1, int16_t y2, int16_t y3, uint32_t t_q0_16, int16_t *out);`
- Header contract: No complete adjacent contract is stated; ranges, rounding, aliasing, and failure details must not be inferred from the symbol name.
- Implementation: `src/pchip_segment_q.c`
- Direct CTest call sites: `tests/pchip_segment_q_counterexample.c`, `tests/pchip_segment_q_test_candidate.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_point_lex_compare2_i32`

- Header: `include/geomaris/geomaris_point_lex_compare2_i32.h`
- Declaration: `int8_t geomaris_point_lex_compare2_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by);`
- Header contract: Compare 2D int32 points in tuple order: x first, then y. Returns -1/0/+1.
- Implementation: `src/point_lex_compare2_i32.c`
- Direct CTest call sites: `tests/point_lex_compare2_i32_test_c.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_polygon_evenodd_contains_i32`

- Header: `include/geomaris/geomaris_polygon_evenodd_contains_i32.h`
- Declaration: `bool geomaris_polygon_evenodd_contains_i32(const geomaris_point_i32 *vertices, size_t vertex_count, int32_t point_x, int32_t point_y, bool *contains);`
- Header contract: Even-odd fill rule for a caller-owned vertex array. Requires at least three vertices and non-null array/result. A query exactly on a polygon edge or vertex is rejected; the output is written only on success.
- Implementation: `src/polygon_evenodd_contains_i32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`, `tests/polygon_membership_test.c`
- Validation: 100,000 fixed-seed rectangle queries plus 100,000 seeded small-coordinate polygon paths (including concave and self-intersecting paths), checked against an independent int64 cross-product/horizontal-ray reference; includes reverse winding, edge/vertex rejection and output preservation. GCC Debug/Release targeted CTest PASS.
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_polygon_winding_number_i32`

- Header: `include/geomaris/geomaris_polygon_winding_number_i32.h`
- Declaration: `bool geomaris_polygon_winding_number_i32(const geomaris_point_i32 *vertices, size_t vertex_count, int32_t point_x, int32_t point_y, int32_t *winding);`
- Header contract: Signed winding count for a caller-owned vertex array. Requires at least three vertices, at most `INT32_MAX` vertices, and non-null array/result. A query exactly on a polygon edge or vertex is rejected; the output is written only on success.
- Implementation: `src/polygon_winding_number_i32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`, `tests/polygon_membership_test.c`
- Validation: 100,000 fixed-seed rectangle queries plus 100,000 seeded small-coordinate polygon paths (including concave and self-intersecting paths), checked against an independent int64 cross-product/horizontal-ray reference; includes reversed orientation, edge/vertex rejection, invalid length and output preservation. GCC Debug/Release targeted CTest PASS.
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_quat_angle_error_q`

- Header: `include/geomaris/geomaris_quat_angle_error_q.h`
- Declaration: `bool geomaris_quat_angle_error_q(const int32_t a_q1_30[4], const int32_t b_q1_30[4], uint32_t *angle_turns_q0_32);`
- Header contract: Shortest physical rotation angle between quaternions as Q0.32 full turns.
- Implementation: `src/quat_angle_error_q.c`
- Direct CTest call sites: `tests/quat_angle_error_q_driver.c`, `tests/quat_angle_error_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_quat_from_euler_q`

- Header: `include/geomaris/geomaris_quat_from_euler_q.h`
- Declaration: `bool geomaris_quat_from_euler_q(uint32_t roll_turns_q0_32,uint32_t pitch_turns_q0_32, uint32_t yaw_turns_q0_32,int32_t output_q1_30[4]);`
- Header contract: Active intrinsic XYZ / extrinsic ZYX roll-pitch-yaw; angles are Q0.32 turns.
- Implementation: `src/quat_from_euler_q.c`
- Direct CTest call sites: `tests/quat_from_euler_q_driver.c`, `tests/quat_from_euler_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_quat_integrate_gyro_q`

- Header: `include/geomaris/geomaris_quat_integrate_gyro_q.h`
- Declaration: `bool geomaris_quat_integrate_gyro_q(const int32_t orientation_q1_30[4], const int32_t gyro_rad_s_q16_16[3],uint32_t dt_us, int32_t output_q1_30[4]);`
- Header contract: Body-frame gyro in Q16.16 radians/second, dt in microseconds (<=100 ms).
- Implementation: `src/quat_integrate_gyro_q.c`
- Direct CTest call sites: `tests/quat_integrate_gyro_q_driver.c`, `tests/quat_integrate_gyro_q_long_run.c`, `tests/quat_integrate_gyro_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_quat_inverse_q`

- Header: `include/geomaris/geomaris_quat_inverse_q.h`
- Declaration: `bool geomaris_quat_inverse_q(const int32_t input_q1_30[4], int32_t output_q1_30[4]);`
- Header contract: Compute the general scalar-first Q1.30 inverse; reject zero/unrepresentable.
- Implementation: `src/quat_inverse_q.c`
- Direct CTest call sites: `tests/quat_inverse_q_driver.c`, `tests/quat_inverse_q_test_properties.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_quat_to_axis_angle_q`

- Header: `include/geomaris/geomaris_quat_to_axis_angle_q.h`
- Declaration: `bool geomaris_quat_to_axis_angle_q(const int32_t quaternion_q1_30[4], geomaris_quat_axis_angle_q *result);`
- Header contract: Canonical angle [0, half-turn]; identity maps to zero axis and zero angle.
- Implementation: `src/quat_to_axis_angle_q.c`
- Direct CTest call sites: `tests/quat_to_axis_angle_q_driver.c`, `tests/quat_to_axis_angle_q_test_properties.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_quat_to_euler_q`

- Header: `include/geomaris/geomaris_quat_to_euler_q.h`
- Declaration: `bool geomaris_quat_to_euler_q(const int32_t quaternion_q1_30[4],int32_t euler_turns_q0_32[3]);`
- Header contract: Active intrinsic XYZ/extrinsic ZYX; signed Q0.32 full-turn roll,pitch,yaw.
- Implementation: `src/quat_to_euler_q.c`
- Direct CTest call sites: `tests/quat_to_euler_q_driver.c`, `tests/quat_to_euler_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_rotation_matrix3_apply_q`

- Header: `include/geomaris/geomaris_rotation_matrix3_apply_q.h`
- Declaration: `bool geomaris_rotation_matrix3_apply_q(const geomaris_matrix3_q *matrix_q1_30, const int32_t vector_q1_30[3], int32_t output_q1_30[3]);`
- Header contract: Apply a row-major Q1.30 matrix to a Q1.30 vector. Each dot product is rounded nearest-even once. False on invalid pointers, int64 sum overflow, or int32 output overflow; failure preserves output. Output may alias vector.
- Implementation: `src/rotation_matrix3_apply_q.c`
- Direct CTest call sites: `tests/rotation_matrix3_apply_q_driver.c`, `tests/rotation_matrix3_apply_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_rotation_matrix3_compose_q`

- Header: `include/geomaris/geomaris_rotation_matrix3_compose_q.h`
- Declaration: `bool geomaris_rotation_matrix3_compose_q(const geomaris_matrix3_q *left, const geomaris_matrix3_q *right, geomaris_matrix3_q *output);`
- Header contract: Compose active row-major Q1.30 transforms: output = left * right. Failure preserves output; output may alias either input.
- Implementation: `src/rotation_matrix3_compose_q.c`
- Direct CTest call sites: `tests/rotation_matrix3_compose_q_driver.c`, `tests/rotation_matrix3_compose_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_rotation_matrix3_from_euler_q`

- Header: `include/geomaris/geomaris_rotation_matrix3_from_euler_q.h`
- Declaration: `bool geomaris_rotation_matrix3_from_euler_q(uint32_t roll,uint32_t pitch,uint32_t yaw,int32_t output_q1_30[9]);`
- Header contract: Active intrinsic XYZ/extrinsic ZYX, Q0.32 full-turn angles; row-major Q1.30.
- Implementation: `src/rotation_matrix3_from_euler_q.c`
- Direct CTest call sites: `tests/rotation_matrix3_from_euler_q_driver.c`, `tests/rotation_matrix3_from_euler_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_rotation_matrix3_from_quat_q`

- Header: `include/geomaris/geomaris_rotation_matrix3_from_quat_q.h`
- Declaration: `bool geomaris_rotation_matrix3_from_quat_q(const int32_t quaternion_q1_30[4], geomaris_matrix3_q *output_q1_30);`
- Header contract: Normalize a nonzero scalar-first Q1.30 quaternion and produce its active row-major Q1.30 rotation matrix. Failure preserves output.
- Implementation: `src/rotation_matrix3_from_quat_q.c`
- Direct CTest call sites: `tests/rotation_matrix3_from_quat_q_driver.c`, `tests/rotation_matrix3_from_quat_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_rotation_matrix3_orthogonality_hint_q`

- Header: `include/geomaris/geomaris_rotation_matrix3_orthogonality_hint_q.h`
- Declaration: `bool geomaris_rotation_matrix3_orthogonality_hint_q(const geomaris_matrix3_q *matrix_q1_30, uint64_t *max_residual_q2_60);`
- Header contract: Return the maximum raw Q2.60 row-dot residual from the identity matrix.
- Implementation: `src/rotation_matrix3_orthogonality_hint_q.c`
- Direct CTest call sites: `tests/rotation_matrix3_orthogonality_hint_q_driver.c`, `tests/rotation_matrix3_orthogonality_hint_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_sector_distance_u32`

- Header: `include/geomaris/geomaris_sector_distance_u32.h`
- Declaration: `uint32_t geomaris_sector_distance_u32(uint32_t a, uint32_t b);`
- Header contract: Shortest unsigned distance on the uint32 phase ring; result is <= 2^31.
- Implementation: `src/sector_distance_u32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`, `tests/package_consumer/main.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_sphere_contains3_i32`

- Header: `include/geomaris/geomaris_sphere_contains3_i32.h`
- Declaration: `bool geomaris_sphere_contains3_i32(int32_t cx,int32_t cy,int32_t cz,uint32_t radius, int32_t x,int32_t y,int32_t z);`
- Header contract: No complete adjacent contract is stated; ranges, rounding, aliasing, and failure details must not be inferred from the symbol name.
- Implementation: `src/sphere_contains3_i32.c`
- Direct CTest call sites: `tests/sphere_contains3_i32_test_c.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_sphere_overlap3_i32`

- Header: `include/geomaris/geomaris_sphere_overlap3_i32.h`
- Declaration: `bool geomaris_sphere_overlap3_i32(int32_t ax,int32_t ay,int32_t az,uint32_t ar, int32_t bx,int32_t by,int32_t bz,uint32_t br);`
- Header contract: No complete adjacent contract is stated; ranges, rounding, aliasing, and failure details must not be inferred from the symbol name.
- Implementation: `src/sphere_overlap3_i32.c`
- Direct CTest call sites: `tests/sphere_overlap3_i32_test_c.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_triangle_centroid_i32`

- Header: `include/geomaris/geomaris_triangle_centroid_i32.h`
- Declaration: `bool geomaris_triangle_centroid_i32(int32_t ax, int32_t ay, int32_t bx, int32_t by, int32_t cx, int32_t cy, int32_t *centroid_x, int32_t *centroid_y);`
- Header contract: Public declaration; see the API reference for current contract and validation status.
- Implementation: `src/triangle_centroid_i32.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_triangle_contains_edgeaware_i32`

- Header: `include/geomaris/geomaris_triangle_contains_edgeaware_i32.h`
- Declaration: `bool geomaris_triangle_contains_edgeaware_i32(int32_t ax, int32_t ay, int32_t bx, int32_t by, int32_t cx, int32_t cy, int32_t px, int32_t py, bool *contains);`
- Header contract: Closed edge-aware point-in-triangle test; false on degenerate triangles or a null result pointer. The result is written only on success.
- Implementation: `src/triangle_contains_edgeaware_support.c`
- Direct CTest call sites: `tests/triangle_contains_edgeaware_i32_test.c`
- Validation: 100,000 fixed-seed differential cases against an independent int64 cross-product reference on bounded coordinates; winding reversal, inclusive edges, full-width endpoint vectors, degenerate rejection, null handling, and output preservation. GCC Debug/Release targeted CTest PASS.
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_vector_angle2_q`

- Header: `include/geomaris/geomaris_vector_angle2_q.h`
- Declaration: `bool geomaris_vector_angle2_q(const int16_t a_q15[2], const int16_t b_q15[2], uint32_t *angle_turns_q0_32);`
- Header contract: Unsigned angle from a to b, as Q0.32 turns in [0, 1/2].
- Implementation: `src/vector_angle2_q.c`
- Direct CTest call sites: `tests/vector_angle2_q_test_angle.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_vector_angle3_q`

- Header: `include/geomaris/geomaris_vector_angle3_q.h`
- Declaration: `bool geomaris_vector_angle3_q(const int16_t a_q15[3], const int16_t b_q15[3], uint32_t *angle_turns_q0_32);`
- Header contract: Unsigned smaller angle between signed Q15 3D vectors, Q0.32 turns [0,1/2].
- Implementation: `src/vector_angle3_q.c`
- Direct CTest call sites: `tests/vector_angle3_q_test_angle3.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_vector_clamp_mag3_q`

- Header: `include/geomaris/geomaris_vector_clamp_mag3_q.h`
- Declaration: `bool geomaris_vector_clamp_mag3_q(const int16_t input_q15[3], int16_t max_magnitude_q15, int16_t output_q15[3]);`
- Header contract: Clamp signed-Q15 int16 3D vector magnitude to nonnegative raw-Q15 radius.
- Implementation: `src/vector_clamp_mag3_q.c`
- Direct CTest call sites: `tests/vector_clamp_mag3_q_test_clamp.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_vector_cosine2_q`

- Header: `include/geomaris/geomaris_vector_cosine2_q.h`
- Declaration: `bool geomaris_vector_cosine2_q(const int16_t a_q15[2], const int16_t b_q15[2], int16_t *cosine_q15);`
- Header contract: Signed Q15 cosine similarity for two nonzero signed-Q15 2D vectors.
- Implementation: `src/vector_cosine2_q.c`
- Direct CTest call sites: `tests/vector_cosine2_q_test_cosine.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_vector_cosine3_q`

- Header: `include/geomaris/geomaris_vector_cosine3_q.h`
- Declaration: `bool geomaris_vector_cosine3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t *cosine_q15);`
- Header contract: Signed Q15 cosine similarity for two nonzero signed-Q15 3D vectors.
- Implementation: `src/vector_cosine3_q.c`
- Direct CTest call sites: `tests/vector_cosine3_q_test_cosine.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_vector_lerp_norm2_q`

- Header: `include/geomaris/geomaris_vector_lerp_norm2_q.h`
- Declaration: `bool geomaris_vector_lerp_norm2_q(const int16_t a[2], const int16_t b[2], uint32_t t_q16, int16_t out[2]);`
- Header contract: Interpolate int16 Q15 components using Q0.16 t in [0,65536], nearest-even; normalize the rounded intermediate to symmetric Q15 unit length.
- Implementation: `src/vector_lerp_norm2_q.c`
- Direct CTest call sites: `tests/vector_lerp_norm2_q_boundary.c`, `tests/vector_lerp_norm2_q_test.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_vector_project3_q`

- Header: `include/geomaris/geomaris_vector_project3_q.h`
- Declaration: `bool geomaris_vector_project3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t out_q15[3]);`
- Header contract: Project signed-Q15 int16 vector a onto nonzero vector b; fail atomically if output does not fit.
- Implementation: `src/vector_project3_q.c`
- Direct CTest call sites: `tests/vector_project3_q_test_project.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_vector_reflect3_q`

- Header: `include/geomaris/geomaris_vector_reflect3_q.h`
- Declaration: `bool geomaris_vector_reflect3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t out_q15[3]);`
- Header contract: Reflect a signed-Q15 vector across the plane with nonzero normal b; fail atomically if output does not fit.
- Implementation: `src/vector_reflect3_q.c`
- Direct CTest call sites: `tests/vector_reflect3_q_test_reflect.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_vector_reject3_q`

- Header: `include/geomaris/geomaris_vector_reject3_q.h`
- Declaration: `bool geomaris_vector_reject3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t out_q15[3]);`
- Header contract: Remove the component of signed-Q15 int16 a parallel to nonzero b; fail atomically if output does not fit.
- Implementation: `src/vector_reject3_q.c`
- Direct CTest call sites: `tests/vector_reject3_q_test_reject.c`
- Current revision hardware test: `HW NOT VERIFIED`.

## `geomaris_world_to_local2_q`

- Header: `include/geomaris/geomaris_world_to_local2_q.h`
- Declaration: `bool geomaris_world_to_local2_q(const geomaris_matrix2_q *local_to_world_matrix, const int32_t translation[2], const int32_t world[2], unsigned fractional_bits, int32_t local[2]);`
- Header contract: No complete adjacent contract is stated; ranges, rounding, aliasing, and failure details must not be inferred from the symbol name.
- Implementation: `src/world_to_local2_q.c`
- Direct CTest call sites: `tests/direct_api_smoke_missing.c`
- Current revision hardware test: `HW NOT VERIFIED`.
