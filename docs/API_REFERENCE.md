# Geomaris API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **93**. Candidate source packages assigned: **80**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_aabb2_distance2_i32`

- Header: `include/pc_aabb2_distance2_i32.h`
- Declaration: `bool pc_aabb2_distance2_i32(int32_t a_min_x, int32_t a_min_y, int32_t a_max_x, int32_t a_max_y, int32_t b_min_x, int32_t b_min_y, int32_t b_max_x, int32_t b_max_y, uint64_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1905_aabb2-distance2-i32_pc_aabb2_distance2_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_aabb2_union_i32`

- Header: `include/pc_aabb2_union_i32.h`
- Declaration: `bool pc_aabb2_union_i32(int32_t a_min_x, int32_t a_min_y, int32_t a_max_x, int32_t a_max_y, int32_t b_min_x, int32_t b_min_y, int32_t b_max_x, int32_t b_max_y, int32_t out[4]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1903_aabb2-union-i32_pc_aabb2_union_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_aabb3_distance2_i32`

- Header: `include/pc_aabb3_distance2_i32.h`
- Declaration: `bool pc_aabb3_distance2_i32(int32_t ax0,int32_t ay0,int32_t az0,int32_t ax1,int32_t ay1,int32_t az1, int32_t bx0,int32_t by0,int32_t bz0,int32_t bx1,int32_t by1,int32_t bz1, uint64_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1910_aabb3-distance2-i32_pc_aabb3_distance2_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_aabb3_union_i32`

- Header: `include/pc_aabb3_union_i32.h`
- Declaration: `bool pc_aabb3_union_i32(int32_t a0,int32_t a1,int32_t a2,int32_t a3,int32_t a4,int32_t a5, int32_t b0,int32_t b1,int32_t b2,int32_t b3,int32_t b4,int32_t b5, int32_t out[6]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1908_aabb3-union-i32_pc_aabb3_union_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_affine2_compose_q`

- Header: `include/pc_affine2_compose_q.h`
- Declaration: `bool pc_affine2_compose_q(const pc_matrix2_q *outer_matrix, const int32_t outer_translation[2], const pc_matrix2_q *inner_matrix, const int32_t inner_translation[2], unsigned fractional_bits, pc_matrix2_q *output_matrix, int32_t output_translation[2]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0807_affine2-compose-q_pc_affine2_compose_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_affine2_inverse_q`

- Header: `include/pc_affine2_inverse_q.h`
- Declaration: `bool pc_affine2_inverse_q(const pc_matrix2_q *input, unsigned fractional_bits, pc_matrix2_q *inverse);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0808_affine2-inverse-q_pc_affine2_inverse_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_along_track_progress_q`

- Header: `include/pc_along_track_progress_q.h`
- Declaration: `bool pc_along_track_progress_q(int16_t ax, int16_t ay, int16_t bx, int16_t by, int16_t px, int16_t py, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0828_along-track-progress-q_pc_along_track_progress_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_angle_distance_q`

- Header: `include/pc_angle_distance_q.h`
- Declaration: `bool pc_angle_distance_q(int32_t a_q16, int32_t b_q16, uint32_t *distance_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1329_angle-distance-q_pc_angle_distance_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_annulus_contains_q`

- Header: `include/pc_annulus_contains_q.h`
- Declaration: `bool pc_annulus_contains_q(int16_t x_q8_8, int16_t y_q8_8, int16_t center_x_q8_8, int16_t center_y_q8_8, uint16_t inner_radius_q8_8, uint16_t outer_radius_q8_8);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3686_annulus-contains-q_pc_annulus_contains_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_approx_segment_count_u32`

- Header: `include/pc_approx_segment_count_u32.h`
- Declaration: `bool pc_approx_segment_count_u32(const int32_t *samples, uint32_t count, uint32_t tolerance_q, uint16_t *segment_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4372_approx-segment-count-u32_pc_approx_segment_count_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_approx_segment_slope_q`

- Header: `include/pc_approx_segment_slope_q.h`
- Declaration: `bool pc_approx_segment_slope_q(int32_t x0, int32_t y0, int32_t x1, int32_t y1, unsigned fractional_bits, int32_t *slope_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4362_approx-segment-slope-q_pc_approx_segment_slope_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_approx_split_point_u32`

- Header: `include/pc_approx_split_point_u32.h`
- Declaration: `bool pc_approx_split_point_u32(const int32_t *samples, uint32_t count, uint32_t *split_index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4364_approx-split-point-u32_pc_approx_split_point_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_area2_signed_i32`

- Header: `include/pc_area2_signed_i32.h`
- Declaration: `bool pc_area2_signed_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by, int32_t cx,int32_t cy,pc_signed_area2_i32 *area);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1951_area2-signed-i32_pc_area2_signed_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_barycentric_interp_triangle_q`

- Header: `include/pc_barycentric_interp_triangle_q.h`
- Declaration: `bool pc_barycentric_interp_triangle_q( int16_t ax, int16_t ay, int16_t value_a_q15, int16_t bx, int16_t by, int16_t value_b_q15, int16_t cx, int16_t cy, int16_t value_c_q15, int16_t px, int16_t py, int16_t *value_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0863_barycentric-interp-triangle-q_pc_barycentric_interp_triangle_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bearing2_q`

- Header: `include/roundmath/pc_bearing2_q.h`
- Declaration: `bool pc_bearing2_q(int32_t origin_x, int32_t origin_y, int32_t target_x, int32_t target_y, uint32_t *bearing_turns_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_bearing2_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_binary_bbox_update_i32`

- Header: `include/pc_binary_bbox_update_i32.h`
- Declaration: `bool pc_binary_bbox_update_i32(pc_bbox_accumulator2_i32 *state, int32_t x, int32_t y);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3516_binary-bbox-update-i32_pc_binary_bbox_update_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_capsule_contains2_i32`

- Header: `include/pc_capsule_contains2_i32.h`
- Declaration: `bool pc_capsule_contains2_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by, int32_t px,int32_t py,uint32_t r);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1914_capsule-contains2-i32_pc_capsule_contains2_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_capsule_overlap2_i32`

- Header: `include/pc_capsule_overlap2_i32.h`
- Declaration: `bool pc_capsule_overlap2_i32(int32_t ax0,int32_t ay0,int32_t ax1,int32_t ay1,uint32_t ar, int32_t bx0,int32_t by0,int32_t bx1,int32_t by1,uint32_t br);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1915_capsule-overlap2-i32_pc_capsule_overlap2_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_checked_add_i64`

- Header: `include/roundmath/checked_add_i64.h`
- Declaration: `bool pc_checked_add_i64(int64_t a, int64_t b, int64_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_checked_add_i64.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_classify_manhattan_small_i32`

- Header: `include/pc_classify_manhattan_small_i32.h`
- Declaration: `bool pc_classify_manhattan_small_i32( const int32_t *sample, const int32_t *centers, uint8_t center_count, uint8_t dimension, uint8_t *class_index);`
- Header description: Select the nearest row-major int32 centroid by exact Manhattan distance. Counts and dimension must be in 1..8. Equal distances choose the lowest centroid index. False on invalid arguments and preserve *class_index.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4486_classify-manhattan-small-i32_pc_classify_manhattan_small_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_coplanar4_i32`

- Header: `include/pc_coplanar4_i32.h`
- Declaration: `bool pc_coplanar4_i32(int32_t ax,int32_t ay,int32_t az, int32_t bx,int32_t by,int32_t bz, int32_t cx,int32_t cy,int32_t cz, int32_t dx,int32_t dy,int32_t dz);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1947_coplanar4-i32_pc_coplanar4_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cross_track_error_q`

- Header: `include/pc_cross_track_error_q.h`
- Declaration: `bool pc_cross_track_error_q(int16_t ax, int16_t ay, int16_t bx, int16_t by, int16_t px, int16_t py, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0827_cross-track-error-q_pc_cross_track_error_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_line_side_i32`

- Header: `include/pc_line_side_i32.h`
- Declaration: `bool pc_experiment_line_side_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by, int32_t px,int32_t py,int8_t *side);`
- Header description: Exact side of directed line A->B: +1 left, -1 right, 0 collinear. Degenerate A==B returns false and preserves side.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0481_line-side-i32_pc_line_side_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_feasible_intersection_i32`

- Header: `include/pc_feasible_intersection_i32.h`
- Declaration: `bool pc_feasible_intersection_i32(int32_t a_lower, int32_t a_upper, int32_t b_lower, int32_t b_upper, int32_t *out_lower, int32_t *out_upper);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1872_feasible-intersection-i32_pc_feasible_intersection_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_geo_bbox_contains_q`

- Header: `include/pc_geo_bbox_contains_q.h`
- Declaration: `bool pc_geo_bbox_contains_q(int32_t latitude_q16_16, int32_t longitude_q16_16, int32_t south_q16_16, int32_t north_q16_16, int32_t west_q16_16,`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3713_geo-bbox-contains-q_pc_geo_bbox_contains_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_geo_bbox_overlap_q`

- Header: `include/pc_geo_bbox_overlap_q.h`
- Declaration: `bool pc_geo_bbox_overlap_q(int32_t a_south_q16_16, int32_t a_north_q16_16, int32_t a_west_q16_16, int32_t a_east_q16_16, int32_t b_south_q16_16, int32_t b_north_q16_16, int32_t b_west_q16_16, int32_t b_east_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3714_geo-bbox-overlap-q_pc_geo_bbox_overlap_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_geo_delta_lat_q`

- Header: `include/pc_geo_delta_lat_q.h`
- Declaration: `bool pc_geo_delta_lat_q(int32_t from_lat_q16_16, int32_t to_lat_q16_16, int32_t *delta_lat_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3703_geo-delta-lat-q_pc_geo_delta_lat_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_geo_delta_lon_q`

- Header: `include/pc_geo_delta_lon_q.h`
- Declaration: `int32_t pc_geo_delta_lon_q(int32_t from_lon_q16_16, int32_t to_lon_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3704_geo-delta-lon-q_pc_geo_delta_lon_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_geo_lon_wrap_q`

- Header: `include/pc_geo_lon_wrap_q.h`
- Declaration: `int32_t pc_geo_lon_wrap_q(int32_t longitude_degrees_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3702_geo-lon-wrap-q_pc_geo_lon_wrap_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_heading_pitch_from_vec3_q`

- Header: `include/pc_heading_pitch_from_vec3_q.h`
- Declaration: `bool pc_heading_pitch_from_vec3_q(const int32_t vector_q1_30[3], uint32_t *heading_turns_q0_32, int32_t *pitch_turns_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1384_heading-pitch-from-vec3-q_pc_heading_pitch_from_vec3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_incircle2_exact_i32`

- Header: `include/pc_incircle2_exact_i32.h`
- Declaration: `bool pc_incircle2_exact_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by, int32_t cx,int32_t cy,int32_t dx,int32_t dy, int8_t *position);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1942_incircle2-exact-i32_pc_incircle2_exact_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_integer_line_interp_init_i32`

- Header: `include/pc_integer_line_interp_step_i32.h`
- Declaration: `bool pc_integer_line_interp_init_i32(pc_integer_line_interp_state_i32 *state, int32_t start, int32_t target, uint32_t intervals, uint32_t initial_phase);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2076_integer-line-interp-step-i32_pc_integer_line_interp_step_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_integer_line_interp_step_i32`

- Header: `include/pc_integer_line_interp_step_i32.h`
- Declaration: `pc_integer_line_interp_step_i32(pc_integer_line_interp_state_i32 *state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2076_integer-line-interp-step-i32_pc_integer_line_interp_step_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lens_radial_r2_q`

- Header: `include/pc_lens_radial_r2_q.h`
- Declaration: `bool pc_lens_radial_r2_q(int32_t x_q1_30, int32_t y_q1_30, uint64_t *r2_q2_60);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3541_lens-radial-r2-q_pc_lens_radial_r2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_line_side_i32`

- Header: `include/roundmath/line_side_i32.h`
- Declaration: `bool pc_line_side_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by, int32_t px,int32_t py,int8_t *side);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0481_line-side-i32_pc_line_side_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lut_linear_error_i32`

- Header: `include/pc_lut_linear_error_i32.h`
- Declaration: `bool pc_lut_linear_error_i32(const int32_t *samples, uint32_t count, uint64_t *numerator);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4347_lut-linear-error-i32_pc_lut_linear_error_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lut_merge_segments_u32`

- Header: `include/pc_lut_merge_segments_u32.h`
- Declaration: `bool pc_lut_merge_segments_u32(const uint32_t *x, const uint32_t *y, uint32_t count, uint32_t *indices, uint32_t capacity, uint32_t *written);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4350_lut-merge-segments-u32_pc_lut_merge_segments_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lut_reduce_points_u32`

- Header: `include/pc_lut_reduce_points_u32.h`
- Declaration: `bool pc_lut_reduce_points_u32(const uint32_t *values, uint32_t count, uint32_t *indices, uint32_t capacity, uint32_t *written);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4349_lut-reduce-points-u32_pc_lut_reduce_points_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_matrix2_condition_hint_q`

- Header: `include/pc_matrix2_condition_hint_q.h`
- Declaration: `bool pc_matrix2_condition_hint_q(const pc_matrix2_q *matrix, uint16_t *hint_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0538_matrix2-condition-hint-q_pc_matrix2_condition_hint_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_matrix2_is_singular_q`

- Header: `include/pc_matrix2_is_singular_q.h`
- Declaration: `bool pc_matrix2_is_singular_q(const pc_matrix2_q *matrix, bool *is_singular);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0539_matrix2-is-singular-q_pc_matrix2_is_singular_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_matrix2_scale_q`

- Header: `include/pc_matrix2_scale_q.h`
- Declaration: `bool pc_matrix2_scale_q(const pc_matrix2_q *input, int32_t factor_q, uint8_t frac_bits, pc_matrix2_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0525_matrix2-scale-q_pc_matrix2_scale_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_matrix2_solve_q`

- Header: `include/pc_matrix2_solve_q.h`
- Declaration: `bool pc_matrix2_solve_q(const pc_matrix2_q *matrix, int32_t rhs_x_q15, int32_t rhs_y_q15, int32_t *solution_x_q15, int32_t *solution_y_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0527_matrix2-solve-q_pc_matrix2_solve_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_matrix3_det_q`

- Header: `include/pc_matrix3_det_q.h`
- Declaration: `bool pc_matrix3_det_q(const pc_matrix3_q15 *matrix, int64_t *determinant_q45);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0528_matrix3-det-q_pc_matrix3_det_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_matrix3_mul_q`

- Header: `include/pc_matrix3_mul_q.h`
- Declaration: `bool pc_matrix3_mul_q(const pc_matrix3_q15 *left, const pc_matrix3_q15 *right, pc_matrix3_q15 *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0535_matrix3-mul-q_pc_matrix3_mul_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_matrix3_scale_q`

- Header: `include/pc_matrix3_scale_q.h`
- Declaration: `bool pc_matrix3_scale_q(const pc_matrix3_q15 *input, int32_t factor_q, uint8_t frac_bits, pc_matrix3_q15 *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0532_matrix3-scale-q_pc_matrix3_scale_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_matrix3_transpose_q`

- Header: `include/pc_matrix3_transpose_q.h`
- Declaration: `bool pc_matrix3_transpose_q(const pc_matrix3_q15 *input, pc_matrix3_q15 *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0531_matrix3-transpose-q_pc_matrix3_transpose_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_matrix3_vector_q`

- Header: `include/pc_matrix3_vector_q.h`
- Declaration: `bool pc_matrix3_vector_q(const pc_matrix3_q15 *matrix, const int16_t vector_q15[3], int32_t result_q15[3]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0530_matrix3-vector-q_pc_matrix3_vector_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_mean3_i32`

- Header: `include/roundmath/mean3_i32.h`
- Declaration: `int32_t pc_mean3_i32(int32_t a, int32_t b, int32_t c);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0489_triangle-centroid-i32_pc_mean3_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_nearest_diagonal2_i32`

- Header: `include/pc_nearest_diagonal2_i32.h`
- Declaration: `bool pc_nearest_diagonal2_i32(int32_t dx, int32_t dy, uint8_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0838_nearest-diagonal2-i32_pc_nearest_diagonal2_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_orient2_exact_i32`

- Header: `include/pc_orient2_exact_i32.h`
- Declaration: `int8_t pc_orient2_exact_i32(int32_t ax, int32_t ay, int32_t bx, int32_t by, int32_t cx, int32_t cy);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1941_orient2-exact-i32_pc_orient2_exact_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_orientation_error_vec3_q`

- Header: `include/pc_orientation_error_vec3_q.h`
- Declaration: `bool pc_orientation_error_vec3_q(const int32_t current_q1_30[4], const int32_t target_q1_30[4], int32_t error_rad_q16_16[3]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1392_orientation-error-vec3-q_pc_orientation_error_vec3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pchip_segment_q`

- Header: `include/pc_pchip_segment_q.h`
- Declaration: `bool pc_pchip_segment_q(int16_t y0, int16_t y1, int16_t y2, int16_t y3, uint32_t t_q0_16, int16_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0867_pchip-segment-q_pc_pchip_segment_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_point_lex_compare2_i32`

- Header: `include/pc_point_lex_compare2_i32.h`
- Declaration: `int8_t pc_point_lex_compare2_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1944_point-lex-compare2-i32_pc_point_lex_compare2_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_polygon_evenodd_contains_i32`

- Header: `include/pc_polygon_evenodd_contains_i32.h`
- Declaration: `bool pc_polygon_evenodd_contains_i32(const pc_point_i32 *vertices, size_t vertex_count, int32_t point_x, int32_t point_y, bool *contains);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0498_polygon-evenodd-contains-i32_pc_polygon_evenodd_contains_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_polygon_winding_number_i32`

- Header: `include/pc_polygon_winding_number_i32.h`
- Declaration: `bool pc_polygon_winding_number_i32(const pc_point_i32 *vertices, size_t vertex_count, int32_t point_x, int32_t point_y, int32_t *winding);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0497_polygon-winding-number-i32_pc_polygon_winding_number_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_div_round_even`

- Header: `include/roundmath/q_div_round_even.h`
- Declaration: `bool pc_q_div_round_even(int32_t a,int32_t b,unsigned fractional_bits,int32_t *quotient);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_q_div_round_even.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_hypot2`

- Header: `include/roundmath/q_hypot2.h`
- Declaration: `bool pc_q_hypot2(int32_t x, int32_t y, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1011_q-normalize-vector2_pc_normalize_vector2.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_hypot3`

- Header: `include/roundmath/q_hypot3.h`
- Declaration: `bool pc_q_hypot3(int32_t x, int32_t y, int32_t z, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1012_q-normalize-vector3_pc_normalize_vector3.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_normalize_vector2_experiment`

- Header: `include/pc_normalize_vector2.h`
- Declaration: `bool pc_q_normalize_vector2_experiment(int32_t x,int32_t y,int32_t *x_q15,int32_t *y_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1011_q-normalize-vector2_pc_normalize_vector2.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_normalize_vector3_experiment`

- Header: `include/pc_normalize_vector3.h`
- Declaration: `bool pc_q_normalize_vector3_experiment(int32_t x,int32_t y,int32_t z,int32_t *x_q15,int32_t *y_q15,int32_t *z_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1012_q-normalize-vector3_pc_normalize_vector3.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_angle_error_q`

- Header: `include/pc_quat_angle_error_q.h`
- Declaration: `bool pc_quat_angle_error_q(const int32_t a_q1_30[4], const int32_t b_q1_30[4], uint32_t *angle_turns_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1374_quat-angle-error-q_pc_quat_angle_error_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_conjugate_q`

- Header: `include/roundmath/pc_quat_conjugate_q.h`
- Declaration: `bool pc_quat_conjugate_q(const int32_t input_q1_30[4], int32_t output_q1_30[4]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_quat_conjugate_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_from_axis_angle_q`

- Header: `include/roundmath/pc_quat_from_axis_angle_q.h`
- Declaration: `bool pc_quat_from_axis_angle_q(const int32_t axis_q1_30[3], uint32_t angle_turns_q0_32, int32_t output_q1_30[4]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_quat_from_axis_angle_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_from_euler_q`

- Header: `include/pc_quat_from_euler_q.h`
- Declaration: `bool pc_quat_from_euler_q(uint32_t roll_turns_q0_32,uint32_t pitch_turns_q0_32, uint32_t yaw_turns_q0_32,int32_t output_q1_30[4]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1376_quat-from-euler-q_pc_quat_from_euler_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_integrate_gyro_q`

- Header: `include/pc_quat_integrate_gyro_q.h`
- Declaration: `bool pc_quat_integrate_gyro_q(const int32_t orientation_q1_30[4], const int32_t gyro_rad_s_q16_16[3],uint32_t dt_us, int32_t output_q1_30[4]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1378_quat-integrate-gyro-q_pc_quat_integrate_gyro_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_inverse_q`

- Header: `include/pc_quat_inverse_q.h`
- Declaration: `bool pc_quat_inverse_q(const int32_t input_q1_30[4], int32_t output_q1_30[4]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1364_quat-inverse-q_pc_quat_inverse_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_mul_q`

- Header: `include/roundmath/pc_quat_mul_q.h`
- Declaration: `bool pc_quat_mul_q(const int32_t a_q1_30[4], const int32_t b_q1_30[4], int32_t output_q1_30[4]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_quat_mul_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_norm2_q`

- Header: `include/roundmath/quat_norm2_q.h`
- Declaration: `bool pc_quat_norm2_q(const int32_t q_q1_30[4], uint64_t *norm2_q2_60);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_quat_norm2_q.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_normalize_q`

- Header: `include/roundmath/quat_normalize_q.h`
- Declaration: `bool pc_quat_normalize_q(const int32_t input_q1_30[4], int32_t output_q1_30[4]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1396_rotation-matrix3-from-quat-q_pc_rotation_matrix3_from_quat_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_sign_canonical_q`

- Header: `include/roundmath/pc_quat_sign_canonical_q.h`
- Declaration: `bool pc_quat_sign_canonical_q(const int32_t input_q1_30[4], int32_t output_q1_30[4]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_quat_sign_canonical_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_to_axis_angle_q`

- Header: `include/pc_quat_to_axis_angle_q.h`
- Declaration: `bool pc_quat_to_axis_angle_q(const int32_t quaternion_q1_30[4], pc_quat_axis_angle_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1371_quat-to-axis-angle-q_pc_quat_to_axis_angle_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_to_euler_q`

- Header: `include/pc_quat_to_euler_q.h`
- Declaration: `bool pc_quat_to_euler_q(const int32_t quaternion_q1_30[4],int32_t euler_turns_q0_32[3]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1377_quat-to-euler-q_pc_quat_to_euler_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_range_intersects_i32`

- Header: `include/roundmath/range_intersects_i32.h`
- Declaration: `bool pc_range_intersects_i32(int32_t a_lower, int32_t a_upper, int32_t b_lower, int32_t b_upper);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_range_intersects_i32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rotation_matrix3_apply_q`

- Header: `include/pc_rotation_matrix3_apply_q.h`
- Declaration: `bool pc_rotation_matrix3_apply_q(const pc_matrix3_q *matrix_q1_30, const int32_t vector_q1_30[3], int32_t output_q1_30[3]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1398_rotation-matrix3-apply-q_pc_rotation_matrix3_apply_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rotation_matrix3_compose_q`

- Header: `include/pc_rotation_matrix3_compose_q.h`
- Declaration: `bool pc_rotation_matrix3_compose_q(const pc_matrix3_q *left, const pc_matrix3_q *right, pc_matrix3_q *output);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1399_rotation-matrix3-compose-q_pc_rotation_matrix3_compose_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rotation_matrix3_from_euler_q`

- Header: `include/pc_rotation_matrix3_from_euler_q.h`
- Declaration: `bool pc_rotation_matrix3_from_euler_q(uint32_t roll,uint32_t pitch,uint32_t yaw,int32_t output_q1_30[9]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1395_rotation-matrix3-from-euler-q_pc_rotation_matrix3_from_euler_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rotation_matrix3_from_quat_q`

- Header: `include/pc_rotation_matrix3_from_quat_q.h`
- Declaration: `bool pc_rotation_matrix3_from_quat_q(const int32_t quaternion_q1_30[4], pc_matrix3_q *output_q1_30);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1396_rotation-matrix3-from-quat-q_pc_rotation_matrix3_from_quat_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rotation_matrix3_orthogonality_hint_q`

- Header: `include/pc_rotation_matrix3_orthogonality_hint_q.h`
- Declaration: `bool pc_rotation_matrix3_orthogonality_hint_q(const pc_matrix3_q *matrix_q1_30, uint64_t *max_residual_q2_60);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1400_rotation-matrix3-orthogonality-hint-q_pc_rotation_matrix3_orthogonality_hint_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sector_distance_u32`

- Header: `include/pc_sector_distance_u32.h`
- Declaration: `uint32_t pc_sector_distance_u32(uint32_t a, uint32_t b);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3693_sector-distance-u32_pc_sector_distance_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sphere_contains3_i32`

- Header: `include/pc_sphere_contains3_i32.h`
- Declaration: `bool pc_sphere_contains3_i32(int32_t cx,int32_t cy,int32_t cz,uint32_t radius, int32_t x,int32_t y,int32_t z);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1911_sphere-contains3-i32_pc_sphere_contains3_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sphere_overlap3_i32`

- Header: `include/pc_sphere_overlap3_i32.h`
- Declaration: `bool pc_sphere_overlap3_i32(int32_t ax,int32_t ay,int32_t az,uint32_t ar, int32_t bx,int32_t by,int32_t bz,uint32_t br);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1912_sphere-overlap3-i32_pc_sphere_overlap3_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_triangle_centroid_i32`

- Header: `include/pc_triangle_centroid_i32.h`
- Declaration: `bool pc_triangle_centroid_i32(int32_t ax, int32_t ay, int32_t bx, int32_t by, int32_t cx, int32_t cy, int32_t *centroid_x, int32_t *centroid_y);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0489_triangle-centroid-i32_pc_triangle_centroid_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_triangle_contains_edgeaware_i32`

- Header: `include/roundmath/triangle_contains_edgeaware_i32.h`
- Declaration: `bool pc_triangle_contains_edgeaware_i32(int32_t ax, int32_t ay, int32_t bx, int32_t by, int32_t cx, int32_t cy, int32_t px, int32_t py, bool *contains);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0488_triangle-contains-edgeaware_pc_triangle_contains_edgeaware_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_vector_angle2_q`

- Header: `include/pc_vector_angle2_q.h`
- Declaration: `bool pc_vector_angle2_q(const int16_t a_q15[2], const int16_t b_q15[2], uint32_t *angle_turns_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0541_vector-angle2-q_pc_vector_angle2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_vector_angle3_q`

- Header: `include/pc_vector_angle3_q.h`
- Declaration: `bool pc_vector_angle3_q(const int16_t a_q15[3], const int16_t b_q15[3], uint32_t *angle_turns_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0542_vector-angle3-q_pc_vector_angle3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_vector_clamp_mag3_q`

- Header: `include/pc_vector_clamp_mag3_q.h`
- Declaration: `bool pc_vector_clamp_mag3_q(const int16_t input_q15[3], int16_t max_magnitude_q15, int16_t output_q15[3]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0550_vector-clamp-mag3-q_pc_vector_clamp_mag3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_vector_cosine2_q`

- Header: `include/pc_vector_cosine2_q.h`
- Declaration: `bool pc_vector_cosine2_q(const int16_t a_q15[2], const int16_t b_q15[2], int16_t *cosine_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0543_vector-cosine2-q_pc_vector_cosine2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_vector_cosine3_q`

- Header: `include/pc_vector_cosine3_q.h`
- Declaration: `bool pc_vector_cosine3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t *cosine_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0544_vector-cosine3-q_pc_vector_cosine3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_vector_lerp_norm2_q`

- Header: `include/pc_vector_lerp_norm2_q.h`
- Declaration: `bool pc_vector_lerp_norm2_q(const int16_t a[2], const int16_t b[2], uint32_t t_q16, int16_t out[2]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0555_vector-lerp-norm2-q_pc_vector_lerp_norm2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_vector_project3_q`

- Header: `include/pc_vector_project3_q.h`
- Declaration: `bool pc_vector_project3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t out_q15[3]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0546_vector-project3-q_pc_vector_project3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_vector_reflect3_q`

- Header: `include/pc_vector_reflect3_q.h`
- Declaration: `bool pc_vector_reflect3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t out_q15[3]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0548_vector-reflect3-q_pc_vector_reflect3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_vector_reject3_q`

- Header: `include/pc_vector_reject3_q.h`
- Declaration: `bool pc_vector_reject3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t out_q15[3]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0547_vector-reject3-q_pc_vector_reject3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_world_to_local2_q`

- Header: `include/pc_world_to_local2_q.h`
- Declaration: `bool pc_world_to_local2_q(const pc_matrix2_q *local_to_world_matrix, const int32_t translation[2], const int32_t world[2], unsigned fractional_bits, int32_t local[2]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0815_world-to-local2-q_pc_world_to_local2_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

## Declarations not implemented in this project

These headers are retained as dependency or provenance artifacts. They are not counted as this project's callable API until a corresponding implementation is included and linked.

- `pc_bbox_of_points2_i32` — `include/roundmath/pc_bbox_of_points2_i32.h`; no definition found under this project's `src/`.

- `pc_checked_sub_i64` — `include/roundmath/checked_sub_i64.h`; no definition found under this project's `src/`.

- `pc_matrix2_transpose_q` — `include/roundmath/matrix2_transpose_q.h`; no definition found under this project's `src/`.

- `pc_one_pole_smoother_q` — `include/roundmath/one_pole_smoother_q.h`; no definition found under this project's `src/`.
