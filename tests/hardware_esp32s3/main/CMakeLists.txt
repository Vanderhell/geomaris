set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/aabb2_distance2_i32_test_c.c"
"${ROOT}/tests/aabb2_union_i32_test_c.c"
"${ROOT}/tests/aabb3_distance2_i32_test_c.c"
"${ROOT}/tests/aabb3_union_i32_test_c.c"
"${ROOT}/tests/area2_signed_i32_test_c.c"
"${ROOT}/tests/barycentric_interp_triangle_q_test_barycentric.c"
"${ROOT}/tests/binary_bbox_update_i32_test_rm_binary_bbox_update_i32.c"
"${ROOT}/tests/classify_manhattan_small_i32_manhattan_cli.c"
"${ROOT}/tests/classify_manhattan_small_i32_test_api_contract.c"
"${ROOT}/tests/coplanar4_i32_test_c.c"
"${ROOT}/tests/direct_api_smoke_missing.c"
"${ROOT}/tests/feasible_intersection_i32_test_feasible_intersection_i32.c"
"${ROOT}/tests/geomaris_lut_linear_error_i32_differential.c"
"${ROOT}/tests/heading_pitch_from_vec3_q_test.c"
"${ROOT}/tests/incircle2_exact_i32_test_c.c"
"${ROOT}/tests/integer_line_interp_step_i32_test_step.c"
"${ROOT}/tests/lens_radial_r2_q_test_implementation.c"
"${ROOT}/tests/line_side_i32_test_line_side.c"
"${ROOT}/tests/matrix2_condition_hint_q_test_condition_hint.c"
"${ROOT}/tests/matrix2_is_singular_q_test_singular.c"
"${ROOT}/tests/matrix2_scale_q_test_scale.c"
"${ROOT}/tests/matrix2_solve_q_test_solve.c"
"${ROOT}/tests/matrix3_det_q_test_det.c"
"${ROOT}/tests/matrix3_mul_q_test_mul.c"
"${ROOT}/tests/matrix3_scale_q_test_scale.c"
"${ROOT}/tests/matrix3_transpose_q_test_transpose.c"
"${ROOT}/tests/matrix3_vector_q_test_matrix_vector.c"
"${ROOT}/tests/orient2_exact_i32_test_c.c"
"${ROOT}/tests/orientation_error_vec3_q_test.c"
"${ROOT}/tests/pchip_segment_q_counterexample.c"
"${ROOT}/tests/pchip_segment_q_test_candidate.c"
"${ROOT}/tests/point_lex_compare2_i32_test_c.c"
"${ROOT}/tests/polygon_membership_test.c"
"${ROOT}/tests/quat_angle_error_q_test.c"
"${ROOT}/tests/quat_from_euler_q_test.c"
"${ROOT}/tests/quat_integrate_gyro_q_long_run.c"
"${ROOT}/tests/quat_integrate_gyro_q_test.c"
"${ROOT}/tests/quat_inverse_q_test_properties.c"
"${ROOT}/tests/quat_to_axis_angle_q_test_properties.c"
"${ROOT}/tests/quat_to_euler_q_test.c"
"${ROOT}/tests/q_normalize_vector3_differential.c"
"${ROOT}/tests/rotation_matrix3_apply_q_test.c"
"${ROOT}/tests/rotation_matrix3_compose_q_test.c"
"${ROOT}/tests/rotation_matrix3_from_euler_q_test.c"
"${ROOT}/tests/rotation_matrix3_from_quat_q_test.c"
"${ROOT}/tests/rotation_matrix3_orthogonality_hint_q_test.c"
"${ROOT}/tests/sphere_contains3_i32_test_c.c"
"${ROOT}/tests/sphere_overlap3_i32_test_c.c"
"${ROOT}/tests/triangle_centroid_i32_test.c"
"${ROOT}/tests/triangle_contains_edgeaware_i32_test.c"
"${ROOT}/tests/vector_angle2_q_test_angle.c"
"${ROOT}/tests/vector_angle3_q_test_angle3.c"
"${ROOT}/tests/vector_clamp_mag3_q_test_clamp.c"
"${ROOT}/tests/vector_cosine2_q_test_cosine.c"
"${ROOT}/tests/vector_cosine3_q_test_cosine.c"
"${ROOT}/tests/vector_lerp_norm2_q_boundary.c"
"${ROOT}/tests/vector_lerp_norm2_q_test.c"
"${ROOT}/tests/vector_project3_q_test_project.c"
"${ROOT}/tests/vector_reflect3_q_test_reflect.c"
"${ROOT}/tests/vector_reject3_q_test_reject.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/aabb2_distance2_i32.c"
"${ROOT}/src/aabb2_union_i32.c"
"${ROOT}/src/aabb3_distance2_i32.c"
"${ROOT}/src/aabb3_union_i32.c"
"${ROOT}/src/affine2_compose_q.c"
"${ROOT}/src/affine2_inverse_q.c"
"${ROOT}/src/along_track_progress_q.c"
"${ROOT}/src/angle_distance_q.c"
"${ROOT}/src/annulus_contains_q.c"
"${ROOT}/src/approx_segment_count_u32.c"
"${ROOT}/src/approx_segment_slope_q.c"
"${ROOT}/src/approx_split_point_u32.c"
"${ROOT}/src/area2_signed_i32.c"
"${ROOT}/src/barycentric_interp_triangle_q.c"
"${ROOT}/src/binary_bbox_update_i32.c"
"${ROOT}/src/capsule_contains2_i32.c"
"${ROOT}/src/capsule_overlap2_i32.c"
"${ROOT}/src/classify_manhattan_small_i32.c"
"${ROOT}/src/coplanar4_i32.c"
"${ROOT}/src/cross_track_error_q.c"
"${ROOT}/src/feasible_intersection_i32.c"
"${ROOT}/src/geo_bbox_contains_q.c"
"${ROOT}/src/geo_bbox_overlap_q.c"
"${ROOT}/src/geo_delta_lat_q.c"
"${ROOT}/src/geo_delta_lon_q.c"
"${ROOT}/src/geo_lon_wrap_q.c"
"${ROOT}/src/heading_pitch_from_vec3_q.c"
"${ROOT}/src/incircle2_exact_i32.c"
"${ROOT}/src/integer_line_interp_init_i32.c"
"${ROOT}/src/internal_bearing2_q.c"
"${ROOT}/src/internal_checked_add_i64.c"
"${ROOT}/src/internal_q_div_round_even.c"
"${ROOT}/src/internal_q_hypot2.c"
"${ROOT}/src/internal_q_hypot3.c"
"${ROOT}/src/internal_quat_conjugate_q.c"
"${ROOT}/src/internal_quat_from_axis_angle_q.c"
"${ROOT}/src/internal_quat_mul_q.c"
"${ROOT}/src/internal_quat_norm2_q.c"
"${ROOT}/src/internal_quat_normalize_q.c"
"${ROOT}/src/internal_quat_sign_canonical_q.c"
"${ROOT}/src/internal_range_intersects_i32.c"
"${ROOT}/src/lens_radial_r2_q.c"
"${ROOT}/src/line_side_i32.c"
"${ROOT}/src/lut_linear_error_i32.c"
"${ROOT}/src/lut_merge_segments_u32.c"
"${ROOT}/src/lut_reduce_points_u32.c"
"${ROOT}/src/matrix2_condition_hint_q.c"
"${ROOT}/src/matrix2_is_singular_q.c"
"${ROOT}/src/matrix2_scale_q.c"
"${ROOT}/src/matrix2_solve_q.c"
"${ROOT}/src/matrix3_det_q.c"
"${ROOT}/src/matrix3_mul_q.c"
"${ROOT}/src/matrix3_scale_q.c"
"${ROOT}/src/matrix3_transpose_q.c"
"${ROOT}/src/matrix3_vector_q.c"
"${ROOT}/src/nearest_diagonal2_i32.c"
"${ROOT}/src/orient2_exact_i32.c"
"${ROOT}/src/orientation_error_vec3_q.c"
"${ROOT}/src/pchip_segment_q.c"
"${ROOT}/src/point_lex_compare2_i32.c"
"${ROOT}/src/polygon_evenodd_contains_i32.c"
"${ROOT}/src/polygon_evenodd_contains_i32_line_side_support.c"
"${ROOT}/src/polygon_winding_number_i32.c"
"${ROOT}/src/polygon_winding_number_i32_line_side_support.c"
"${ROOT}/src/q_normalize_vector2.c"
"${ROOT}/src/q_normalize_vector3.c"
"${ROOT}/src/quat_angle_error_q.c"
"${ROOT}/src/quat_from_euler_q.c"
"${ROOT}/src/quat_integrate_gyro_q.c"
"${ROOT}/src/quat_inverse_q.c"
"${ROOT}/src/quat_to_axis_angle_q.c"
"${ROOT}/src/quat_to_euler_q.c"
"${ROOT}/src/rotation_matrix3_apply_q.c"
"${ROOT}/src/rotation_matrix3_compose_q.c"
"${ROOT}/src/rotation_matrix3_from_euler_q.c"
"${ROOT}/src/rotation_matrix3_from_quat_q.c"
"${ROOT}/src/rotation_matrix3_orthogonality_hint_q.c"
"${ROOT}/src/sector_distance_u32.c"
"${ROOT}/src/sphere_contains3_i32.c"
"${ROOT}/src/sphere_overlap3_i32.c"
"${ROOT}/src/triangle_centroid_i32.c"
"${ROOT}/src/triangle_centroid_i32_mean_support.c"
"${ROOT}/src/triangle_contains_edgeaware_line_side_support.c"
"${ROOT}/src/triangle_contains_edgeaware_support.c"
"${ROOT}/src/vector_angle2_q.c"
"${ROOT}/src/vector_angle3_q.c"
"${ROOT}/src/vector_clamp_mag3_q.c"
"${ROOT}/src/vector_cosine2_q.c"
"${ROOT}/src/vector_cosine3_q.c"
"${ROOT}/src/vector_lerp_norm2_q.c"
"${ROOT}/src/vector_project3_q.c"
"${ROOT}/src/vector_reflect3_q.c"
"${ROOT}/src/vector_reject3_q.c"
"${ROOT}/src/world_to_local2_q.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/src/internal" "${ROOT}/src/internal/geomaris_internal" "${ROOT}/tests")
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/aabb2_distance2_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/aabb2_union_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/aabb3_distance2_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/aabb3_union_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/area2_signed_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/barycentric_interp_triangle_q_test_barycentric.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/binary_bbox_update_i32_test_rm_binary_bbox_update_i32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/classify_manhattan_small_i32_manhattan_cli.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/classify_manhattan_small_i32_test_api_contract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/coplanar4_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/direct_api_smoke_missing.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/feasible_intersection_i32_test_feasible_intersection_i32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/geomaris_lut_linear_error_i32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/heading_pitch_from_vec3_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/incircle2_exact_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/integer_line_interp_step_i32_test_step.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/lens_radial_r2_q_test_implementation.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
set_source_files_properties("${ROOT}/tests/line_side_i32_test_line_side.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_17)
set_source_files_properties("${ROOT}/tests/matrix2_condition_hint_q_test_condition_hint.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_18)
set_source_files_properties("${ROOT}/tests/matrix2_is_singular_q_test_singular.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_19)
set_source_files_properties("${ROOT}/tests/matrix2_scale_q_test_scale.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_20)
set_source_files_properties("${ROOT}/tests/matrix2_solve_q_test_solve.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_21)
set_source_files_properties("${ROOT}/tests/matrix3_det_q_test_det.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_22)
set_source_files_properties("${ROOT}/tests/matrix3_mul_q_test_mul.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_23)
set_source_files_properties("${ROOT}/tests/matrix3_scale_q_test_scale.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_24)
set_source_files_properties("${ROOT}/tests/matrix3_transpose_q_test_transpose.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_25)
set_source_files_properties("${ROOT}/tests/matrix3_vector_q_test_matrix_vector.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_26)
set_source_files_properties("${ROOT}/tests/orient2_exact_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_27)
set_source_files_properties("${ROOT}/tests/orientation_error_vec3_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_28)
set_source_files_properties("${ROOT}/tests/pchip_segment_q_counterexample.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_29)
set_source_files_properties("${ROOT}/tests/pchip_segment_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_30;GEOMARIS_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/point_lex_compare2_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_31)
set_source_files_properties("${ROOT}/tests/polygon_membership_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_32)
set_source_files_properties("${ROOT}/tests/quat_angle_error_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_33)
set_source_files_properties("${ROOT}/tests/quat_from_euler_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_34)
set_source_files_properties("${ROOT}/tests/quat_integrate_gyro_q_long_run.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_35)
set_source_files_properties("${ROOT}/tests/quat_integrate_gyro_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_36)
set_source_files_properties("${ROOT}/tests/quat_inverse_q_test_properties.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_37)
set_source_files_properties("${ROOT}/tests/quat_to_axis_angle_q_test_properties.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_38)
set_source_files_properties("${ROOT}/tests/quat_to_euler_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_39)
set_source_files_properties("${ROOT}/tests/q_normalize_vector3_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_40;GEOMARIS_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/rotation_matrix3_apply_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_41)
set_source_files_properties("${ROOT}/tests/rotation_matrix3_compose_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_42)
set_source_files_properties("${ROOT}/tests/rotation_matrix3_from_euler_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_43)
set_source_files_properties("${ROOT}/tests/rotation_matrix3_from_quat_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_44)
set_source_files_properties("${ROOT}/tests/rotation_matrix3_orthogonality_hint_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_45)
set_source_files_properties("${ROOT}/tests/sphere_contains3_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_46)
set_source_files_properties("${ROOT}/tests/sphere_overlap3_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_47)
set_source_files_properties("${ROOT}/tests/triangle_centroid_i32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_48)
set_source_files_properties("${ROOT}/tests/triangle_contains_edgeaware_i32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_49)
set_source_files_properties("${ROOT}/tests/vector_angle2_q_test_angle.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_50)
set_source_files_properties("${ROOT}/tests/vector_angle3_q_test_angle3.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_51)
set_source_files_properties("${ROOT}/tests/vector_clamp_mag3_q_test_clamp.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_52)
set_source_files_properties("${ROOT}/tests/vector_cosine2_q_test_cosine.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_53)
set_source_files_properties("${ROOT}/tests/vector_cosine3_q_test_cosine.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_54)
set_source_files_properties("${ROOT}/tests/vector_lerp_norm2_q_boundary.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_55)
set_source_files_properties("${ROOT}/tests/vector_lerp_norm2_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_56)
set_source_files_properties("${ROOT}/tests/vector_project3_q_test_project.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_57)
set_source_files_properties("${ROOT}/tests/vector_reflect3_q_test_reflect.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_58)
set_source_files_properties("${ROOT}/tests/vector_reject3_q_test_reject.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_59)
