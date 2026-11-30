cmake_minimum_required(VERSION 3.20)
project(Geomaris VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(CheckCSourceCompiles)

check_c_source_compiles("int main(void) { __extension__ typedef unsigned __int128 geomaris_u128; return (int)(geomaris_u128)1; }" GEOMARIS_HAS_INT128)
if(GEOMARIS_HAS_INT128)
  set(_geomaris_int128_default ON)
else()
  set(_geomaris_int128_default OFF)
endif()

option(GEOMARIS_BUILD_TESTS "Build Geomaris tests" OFF)
option(GEOMARIS_BUILD_EXAMPLES "Build Geomaris examples" OFF)
option(GEOMARIS_STRICT_WARNINGS "Enable strict warnings for Geomaris targets" ON)
option(GEOMARIS_BUILD_INT128_REFERENCE_TESTS "Build optional wide-integer reference tests" ${_geomaris_int128_default})

set(GEOMARIS_SOURCES
    src/aabb2_distance2_i32.c
    src/aabb2_union_i32.c
    src/aabb3_distance2_i32.c
    src/aabb3_union_i32.c
    src/affine2_compose_q.c
    src/affine2_inverse_q.c
    src/along_track_progress_q.c
    src/angle_distance_q.c
    src/annulus_contains_q.c
    src/approx_segment_count_u32.c
    src/approx_segment_slope_q.c
    src/approx_split_point_u32.c
    src/area2_signed_i32.c
    src/barycentric_interp_triangle_q.c
    src/binary_bbox_update_i32.c
    src/capsule_contains2_i32.c
    src/capsule_overlap2_i32.c
    src/classify_manhattan_small_i32.c
    src/coplanar4_i32.c
    src/cross_track_error_q.c
    src/experiment_line_side_i32.c
    src/feasible_intersection_i32.c
    src/geo_bbox_contains_q.c
    src/geo_bbox_overlap_q.c
    src/geo_delta_lat_q.c
    src/geo_delta_lon_q.c
    src/geo_lon_wrap_q.c
    src/heading_pitch_from_vec3_q.c
    src/incircle2_exact_i32.c
    src/integer_line_interp_init_i32.c
    src/internal_bearing2_q.c
    src/internal_checked_add_i64.c
    src/internal_q_div_round_even.c
    src/internal_q_hypot2.c
    src/internal_q_hypot3.c
    src/internal_quat_conjugate_q.c
    src/internal_quat_from_axis_angle_q.c
    src/internal_quat_mul_q.c
    src/internal_quat_norm2_q.c
    src/internal_quat_normalize_q.c
    src/internal_quat_sign_canonical_q.c
    src/internal_range_intersects_i32.c
    src/lens_radial_r2_q.c
    src/lut_linear_error_i32.c
    src/lut_merge_segments_u32.c
    src/lut_reduce_points_u32.c
    src/matrix2_condition_hint_q.c
    src/matrix2_is_singular_q.c
    src/matrix2_scale_q.c
    src/matrix2_solve_q.c
    src/matrix3_det_q.c
    src/matrix3_mul_q.c
    src/matrix3_scale_q.c
    src/matrix3_transpose_q.c
    src/matrix3_vector_q.c
    src/nearest_diagonal2_i32.c
    src/orient2_exact_i32.c
    src/orientation_error_vec3_q.c
    src/pchip_segment_q.c
    src/point_lex_compare2_i32.c
    src/polygon_evenodd_contains_i32.c
    src/polygon_evenodd_contains_i32_line_side_support.c
    src/polygon_winding_number_i32.c
    src/polygon_winding_number_i32_line_side_support.c
    src/q_normalize_vector2_experiment.c
    src/q_normalize_vector3_experiment.c
    src/quat_angle_error_q.c
    src/quat_from_euler_q.c
    src/quat_integrate_gyro_q.c
    src/quat_inverse_q.c
    src/quat_to_axis_angle_q.c
    src/quat_to_euler_q.c
    src/rotation_matrix3_apply_q.c
    src/rotation_matrix3_compose_q.c
    src/rotation_matrix3_from_euler_q.c
    src/rotation_matrix3_from_quat_q.c
    src/rotation_matrix3_orthogonality_hint_q.c
    src/sector_distance_u32.c
    src/sphere_contains3_i32.c
    src/sphere_overlap3_i32.c
    src/triangle_centroid_i32.c
    src/triangle_centroid_i32_mean_support.c
    src/triangle_contains_edgeaware_line_side_support.c
    src/triangle_contains_edgeaware_support.c
    src/vector_angle2_q.c
    src/vector_angle3_q.c
    src/vector_clamp_mag3_q.c
    src/vector_cosine2_q.c
    src/vector_cosine3_q.c
    src/vector_lerp_norm2_q.c
    src/vector_project3_q.c
    src/vector_reflect3_q.c
    src/vector_reject3_q.c
    src/world_to_local2_q.c
)

add_library(geomaris STATIC ${GEOMARIS_SOURCES})
add_library(Geomaris::Geomaris ALIAS geomaris)
set_target_properties(geomaris PROPERTIES
    EXPORT_NAME Geomaris
    C_STANDARD 99
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO)
target_compile_features(geomaris PUBLIC c_std_99)
target_include_directories(geomaris PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories(geomaris PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/internal)
if(UNIX)
  target_link_libraries(geomaris PUBLIC m)
endif()
if(GEOMARIS_STRICT_WARNINGS)
  if(MSVC)
    target_compile_options(geomaris PRIVATE /W4 /WX)
  else()
    target_compile_options(geomaris PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()

if(GEOMARIS_BUILD_EXAMPLES)
  add_executable(geomaris_example_sector_distance examples/sector_distance.c)
  target_link_libraries(geomaris_example_sector_distance PRIVATE Geomaris::Geomaris)
  target_compile_features(geomaris_example_sector_distance PRIVATE c_std_99)
endif()

install(TARGETS geomaris EXPORT GeomarisTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/geomaris/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/geomaris)
install(EXPORT GeomarisTargets FILE GeomarisTargets.cmake NAMESPACE Geomaris::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Geomaris)
configure_package_config_file(cmake/GeomarisConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/GeomarisConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Geomaris)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/GeomarisConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/GeomarisConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/GeomarisConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Geomaris)

if(GEOMARIS_BUILD_TESTS)
  enable_testing()
  file(GLOB GEOMARIS_PUBLIC_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/geomaris/*.h")
  file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
  foreach(public_header IN LISTS GEOMARIS_PUBLIC_HEADERS)
    get_filename_component(header_stem "${public_header}" NAME_WE)
    set(header_source "${CMAKE_CURRENT_BINARY_DIR}/generated/header_${header_stem}.c")
    file(WRITE "${header_source}" "#include <geomaris/${header_stem}.h>\nint main(void) { return 0; }\n")
    add_executable("geomaris_header_${header_stem}" "${header_source}")
    target_link_libraries("geomaris_header_${header_stem}" PRIVATE Geomaris::Geomaris)
    target_compile_features("geomaris_header_${header_stem}" PRIVATE c_std_99)
    add_test(NAME "Geomaris_header_${header_stem}" COMMAND "geomaris_header_${header_stem}")
  endforeach()
  include(CheckLanguage)
  check_language(CXX)
  if(CMAKE_CXX_COMPILER)
    enable_language(CXX)
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "")
    foreach(public_header IN LISTS GEOMARIS_PUBLIC_HEADERS)
      get_filename_component(header_stem "${public_header}" NAME_WE)
      file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "#include <geomaris/${header_stem}.h>\n")
    endforeach()
    file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "int main() { return 0; }\n")
    add_executable(geomaris_cpp_headers "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp")
    target_link_libraries(geomaris_cpp_headers PRIVATE Geomaris::Geomaris)
    set_target_properties(geomaris_cpp_headers PROPERTIES CXX_STANDARD 98 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME Geomaris_cpp_public_headers COMMAND geomaris_cpp_headers)
  endif()
  add_library(geomaris_whole_objects OBJECT ${GEOMARIS_SOURCES})
  target_include_directories(geomaris_whole_objects PRIVATE
      ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src/internal)
  target_compile_features(geomaris_whole_objects PRIVATE c_std_99)
  if(GEOMARIS_STRICT_WARNINGS)
    if(MSVC)
      target_compile_options(geomaris_whole_objects PRIVATE /W4 /WX)
    else()
      target_compile_options(geomaris_whole_objects PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
  endif()
  add_executable(geomaris_whole_archive_check tests/integration/whole_archive_link.c
      $<TARGET_OBJECTS:geomaris_whole_objects>)
  if(UNIX)
    target_link_libraries(geomaris_whole_archive_check PRIVATE m)
  endif()
  add_test(NAME Geomaris_whole_archive_link COMMAND geomaris_whole_archive_check)

  file(GLOB GEOMARIS_TESTS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c")
  foreach(test_source IN LISTS GEOMARIS_TESTS)
    file(READ "${test_source}" test_contents)
    if(test_contents MATCHES "__int128|__uint128_t|int128_t|u128" AND NOT GEOMARIS_BUILD_INT128_REFERENCE_TESTS)
      message(STATUS "Skipping optional wide-integer oracle test on this compiler: ${test_source}")
      continue()
    endif()
    get_filename_component(test_stem "${test_source}" NAME_WE)
    string(SHA1 test_hash "${test_stem}")
    string(SUBSTRING "${test_hash}" 0 10 test_hash)
    set(test_target "geomaris_test_${test_hash}")
    add_executable("${test_target}" "${test_source}")
    target_link_libraries("${test_target}" PRIVATE Geomaris::Geomaris)
    if(UNIX AND test_stem STREQUAL "q_normalize_vector3_experiment_differential")
      target_link_libraries("${test_target}" PRIVATE m)
    endif()
    target_include_directories("${test_target}" PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/internal)
    target_compile_features("${test_target}" PRIVATE c_std_99)
    if(GEOMARIS_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options("${test_target}" PRIVATE /W4 /WX /UNDEBUG)
        target_compile_definitions("${test_target}" PRIVATE _CRT_SECURE_NO_WARNINGS)
      else()
        target_compile_options("${test_target}" PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
        if(test_contents MATCHES "__int128|__uint128_t|int128_t|u128")
          target_compile_options("${test_target}" PRIVATE -Wno-pedantic)
        endif()
      endif()
    endif()
    add_test(NAME "Geomaris_unit_${test_stem}" COMMAND "${test_target}")
  endforeach()
endif()
