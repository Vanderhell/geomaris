# Performance and memory

## ESP32-S3 validation firmware

The validation firmware was built with ESP-IDF v5.5.1 for an ESP32-S3 revision v0.2, configured for 240 MHz and compiled with `-O3`. Its complete app image is 363,872 bytes (0x58d60). This is the entire ESP-IDF test application, test harness and linked library code; it is not an isolated Geomaris library-size measurement.

API cycle observations and linked production-source flash/static RAM contributions are reported in the profile section below. Stack usage was not measured. The test runner stack was configured to 24,576 bytes after the default stack produced a post-run overflow diagnostic; the larger configured stack completed all 60 test programs without an overflow.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). The recorded profile runs applied `-finstrument-functions` to library translation units. The hardware project now exposes this as an opt-in mode (`-D HW_PROFILE_MODE=ON`); normal hardware test builds do not compile profiler hooks or skip profile-only cases. Values are observed cycles per call (mean, minimum and maximum) for calls reached by the profile test set. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.
In profiling mode, five long exhaustive programs are skipped: matrix3 scale, matrix3 transpose, vector angle2, vector angle3 and vector cosine2. Bounded representative calls still reach matrix3 scale/transpose and vector angle3; the other skipped APIs are not claimed as timed unless listed with calls in the table. The regular hardware suite retains the full cases, and its correctness result is separate from this profile run.


The uninstrumented validation link map attributes **50103 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `88` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `geomaris_aabb2_distance2_i32` | 150627 | 460 | 43 | 4692 |
| `geomaris_aabb2_union_i32` | 150628 | 64 | 44 | 1435 |
| `geomaris_aabb3_distance2_i32` | 146658 | 704 | 40 | 5284 |
| `geomaris_aabb3_union_i32` | 146659 | 124 | 43 | 1953 |
| `geomaris_affine2_compose_q` | 1 | 12217 | 12217 | 12217 |
| `geomaris_affine2_inverse_q` | 2 | 16880 | 48 | 33713 |
| `geomaris_along_track_progress_q` | 1 | 15689 | 15689 | 15689 |
| `geomaris_angle_distance_q` | 0 | NOT EXERCISED | — | — |
| `geomaris_annulus_contains_q` | 1 | 817 | 817 | 817 |
| `geomaris_approx_segment_count_u32` | 1 | 6557 | 6557 | 6557 |
| `geomaris_approx_segment_slope_q` | 1 | 3651 | 3651 | 3651 |
| `geomaris_approx_split_point_u32` | 1 | 6411 | 6411 | 6411 |
| `geomaris_area2_signed_i32` | 4 | 2643 | 1250 | 5817 |
| `geomaris_barycentric_interp_triangle_q` | 282301 | 794 | 42 | 4811 |
| `geomaris_binary_bbox_update_i32` | 101254 | 60 | 39 | 863 |
| `geomaris_capsule_contains2_i32` | 1 | 28897 | 28897 | 28897 |
| `geomaris_capsule_overlap2_i32` | 1 | 66704 | 66704 | 66704 |
| `geomaris_classify_manhattan_small_i32` | 8 | 521 | 43 | 3820 |
| `geomaris_coplanar4_i32` | 4 | 10523 | 6241 | 23364 |
| `geomaris_cross_track_error_q` | 1 | 16961 | 16961 | 16961 |
| `geomaris_feasible_intersection_i32` | 202940 | 56 | 43 | 1479 |
| `geomaris_geo_bbox_contains_q` | 1 | 4448 | 4448 | 4448 |
| `geomaris_geo_bbox_overlap_q` | 1 | 3600 | 3600 | 3600 |
| `geomaris_geo_delta_lat_q` | 1 | 527 | 527 | 527 |
| `geomaris_geo_delta_lon_q` | 1 | 1801 | 1801 | 1801 |
| `geomaris_geo_lon_wrap_q` | 8 | 307 | 100 | 1753 |
| `geomaris_heading_pitch_from_vec3_q` | 10009 | 30643 | 45 | 32162 |
| `geomaris_incircle2_exact_i32` | 6567 | 7703 | 38 | 31252 |
| `geomaris_integer_line_interp_init_i32` | 106709 | 221 | 41 | 1669 |
| `geomaris_integer_line_interp_step_i32` | 4209266 | 297 | 228 | 1790 |
| `geomaris_lens_radial_r2_q` | 100005 | 60 | 48 | 649 |
| `geomaris_line_side_i32` | 2538279 | 1170 | 230 | 6531 |
| `geomaris_lut_linear_error_i32` | 100009 | 369 | 46 | 2360672 |
| `geomaris_lut_merge_segments_u32` | 1 | 4667 | 4667 | 4667 |
| `geomaris_lut_reduce_points_u32` | 1 | 2945 | 2945 | 2945 |
| `geomaris_matrix2_condition_hint_q` | 1852236 | 2931 | 44 | 5584 |
| `geomaris_matrix2_is_singular_q` | 690086 | 56 | 56 | 1491 |
| `geomaris_matrix2_scale_q` | 2358256 | 1049 | 47 | 3349 |
| `geomaris_matrix2_solve_q` | 115638 | 2851 | 46 | 6652 |
| `geomaris_matrix3_det_q` | 989829 | 119 | 42 | 1815 |
| `geomaris_matrix3_mul_q` | 1319352 | 2332 | 46 | 4826 |
| `geomaris_matrix3_scale_q` | 64 | 3834 | 3788 | 6734 |
| `geomaris_matrix3_transpose_q` | 64 | 76 | 61 | 1043 |
| `geomaris_matrix3_vector_q` | 1483552 | 762 | 41 | 3589 |
| `geomaris_nearest_diagonal2_i32` | 1 | 676 | 676 | 676 |
| `geomaris_orient2_exact_i32` | 222194 | 1378 | 39 | 7470 |
| `geomaris_orientation_error_vec3_q` | 10011 | 40698 | 46 | 48146 |
| `geomaris_pchip_segment_q` | 534301 | 1703 | 37 | 13093 |
| `geomaris_point_lex_compare2_i32` | 104177 | 36 | 35 | 1542 |
| `geomaris_polygon_evenodd_contains_i32` | 200006 | 6673 | 52 | 13868 |
| `geomaris_polygon_winding_number_i32` | 200007 | 6662 | 47 | 12793 |
| `geomaris_q_normalize_vector2` | 1 | 48491 | 48491 | 48491 |
| `geomaris_q_normalize_vector3` | 114172 | 7630 | 44 | 46992 |
| `geomaris_quat_angle_error_q` | 30007 | 31271 | 46 | 35399 |
| `geomaris_quat_from_euler_q` | 20005 | 73470 | 1334 | 80528 |
| `geomaris_quat_integrate_gyro_q` | 110007 | 35922 | 39 | 41000 |
| `geomaris_quat_inverse_q` | 10008 | 61328 | 50 | 71173 |
| `geomaris_quat_to_axis_angle_q` | 10005 | 26296 | 41 | 31089 |
| `geomaris_quat_to_euler_q` | 10005 | 56654 | 167 | 62899 |
| `geomaris_rotation_matrix3_apply_q` | 9 | 2369 | 47 | 7375 |
| `geomaris_rotation_matrix3_compose_q` | 11 | 6062 | 46 | 12406 |
| `geomaris_rotation_matrix3_from_euler_q` | 10002 | 77564 | 780 | 85705 |
| `geomaris_rotation_matrix3_from_quat_q` | 10006 | 9131 | 43 | 30324 |
| `geomaris_rotation_matrix3_orthogonality_hint_q` | 29688 | 1577 | 43 | 6669 |
| `geomaris_sector_distance_u32` | 1 | 182 | 182 | 182 |
| `geomaris_sphere_contains3_i32` | 162502 | 467 | 247 | 3879 |
| `geomaris_sphere_overlap3_i32` | 350000 | 1445 | 1439 | 6091 |
| `geomaris_triangle_centroid_i32` | 101335 | 533 | 46 | 3090 |
| `geomaris_triangle_contains_edgeaware_i32` | 100009 | 5478 | 41 | 14828 |
| `geomaris_vector_angle2_q` | 0 | NOT EXERCISED | — | — |
| `geomaris_vector_angle3_q` | 64 | 17599 | 17347 | 33341 |
| `geomaris_vector_clamp_mag3_q` | 741269 | 990 | 44 | 5369 |
| `geomaris_vector_cosine2_q` | 0 | NOT EXERCISED | — | — |
| `geomaris_vector_cosine3_q` | 2138649 | 1496 | 50 | 8073 |
| `geomaris_vector_lerp_norm2_q` | 504359 | 1875 | 44 | 12152 |
| `geomaris_vector_project3_q` | 2389218 | 1369 | 46 | 4009 |
| `geomaris_vector_reflect3_q` | 2389218 | 1318 | 47 | 4849 |
| `geomaris_vector_reject3_q` | 2389217 | 1329 | 48 | 3900 |
| `geomaris_world_to_local2_q` | 1 | 26885 | 26885 | 26885 |
