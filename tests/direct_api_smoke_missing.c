#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <limits.h>
#include "geomaris/geomaris_affine2_compose_q.h"
#include "geomaris/geomaris_affine2_inverse_q.h"
#include "geomaris/geomaris_along_track_progress_q.h"
#include "geomaris/geomaris_annulus_contains_q.h"
#include "geomaris/geomaris_approx_segment_count_u32.h"
#include "geomaris/geomaris_approx_segment_slope_q.h"
#include "geomaris/geomaris_approx_split_point_u32.h"
#include "geomaris/geomaris_capsule_contains2_i32.h"
#include "geomaris/geomaris_capsule_overlap2_i32.h"
#include "geomaris/geomaris_cross_track_error_q.h"
#include "geomaris/geomaris_geo_bbox_contains_q.h"
#include "geomaris/geomaris_geo_bbox_overlap_q.h"
#include "geomaris/geomaris_geo_delta_lat_q.h"
#include "geomaris/geomaris_geo_delta_lon_q.h"
#include "geomaris/geomaris_geo_lon_wrap_q.h"
#include "geomaris/geomaris_lut_linear_error_i32.h"
#include "geomaris/geomaris_lut_merge_segments_u32.h"
#include "geomaris/geomaris_lut_reduce_points_u32.h"
#include "geomaris/geomaris_nearest_diagonal2_i32.h"
#include "geomaris/geomaris_polygon_evenodd_contains_i32.h"
#include "geomaris/geomaris_polygon_winding_number_i32.h"
#include "geomaris/geomaris_normalize_vector2.h"
#include "geomaris/geomaris_normalize_vector3.h"
#include "geomaris/geomaris_sector_distance_u32.h"
#include "geomaris/geomaris_triangle_centroid_i32.h"
#include "geomaris/geomaris_world_to_local2_q.h"
#include "geomaris_internal/checked_sub_i64.h"

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

int main(void)
{
    geomaris_matrix2_q identity = {{1, 0, 0, 1}}, result_matrix;
    
    int32_t t0[2] = {0, 0}, t1[2] = {0, 0}, out2[2] = {0, 0};
    int32_t samples[3] = {0, 10, 20}, split_samples[3] = {0, 10, 0};
    int32_t slopes[3] = {0, 2, 0};
    uint32_t x[3] = {0, 1, 2}, y[3] = {0, 1, 2}, indices[3], written = 0;
    uint16_t segments = 0;
    uint32_t split = 0;
    uint64_t error = 0;
    uint8_t diagonal = 0;
    int32_t scalar = 0, geo = 0, qx = 0, qy = 0, qz = 0;
    bool inside = false, overlap = true;
    int32_t local[2] = {0, 0};
    geomaris_point_i32 square[4] = {{0,0},{10,0},{10,10},{0,10}};
    int32_t winding = 0, cx = 0, cy = 0;
    int64_t checked = 17;

    CHECK(geomaris_affine2_compose_q(&identity, t0, &identity, t1, 0, &result_matrix, out2));
    CHECK(result_matrix.element[0] == 1 && result_matrix.element[3] == 1);
    CHECK(geomaris_affine2_inverse_q(&identity, 0, &result_matrix));
    CHECK(result_matrix.element[0] == 1 && result_matrix.element[3] == 1);
    result_matrix = identity;
    CHECK(!geomaris_affine2_inverse_q(&identity, 32u, &result_matrix));
    CHECK(result_matrix.element[0] == 1 && result_matrix.element[3] == 1);
    CHECK(!geomaris_checked_sub_i64(INT64_MIN, 1, &checked) && checked == 17);
    CHECK(!geomaris_checked_sub_i64(INT64_MAX, -1, &checked) && checked == 17);
    CHECK(geomaris_checked_sub_i64(INT64_MIN, INT64_MIN, &checked) && checked == 0);
    CHECK(geomaris_checked_sub_i64(INT64_MIN, -1, &checked) && checked == INT64_MIN + 1);
    CHECK(geomaris_checked_sub_i64(INT64_MAX, 1, &checked) && checked == INT64_MAX - 1);
    CHECK(geomaris_along_track_progress_q(0, 0, 1000, 0, 500, 0, &scalar));
    CHECK(scalar == 500);
    CHECK(geomaris_annulus_contains_q(1, 0, 0, 0, 0, 256));
    CHECK(geomaris_approx_segment_count_u32(samples, 3, 0, &segments));
    CHECK(segments == 1);
    CHECK(geomaris_approx_segment_slope_q(0, 0, 2, 4, 0, &scalar));
    CHECK(scalar == 2);
    CHECK(geomaris_approx_split_point_u32(split_samples, 3, &split));
    CHECK(split == 1);
    CHECK(geomaris_capsule_contains2_i32(0, 0, 10, 0, 5, 1, 1));
    CHECK(!geomaris_capsule_overlap2_i32(0, 0, 10, 0, 1, 0, 3, 10, 3, 1));
    CHECK(geomaris_cross_track_error_q(0, 0, 1000, 0, 0, 500, &scalar));
    CHECK(scalar > 0);
    CHECK(geomaris_geo_bbox_contains_q(0, 0, -65536, 65536, -65536, 65536));
    CHECK(geomaris_geo_bbox_overlap_q(-65536, 65536, -65536, 65536,
                                     0, 131072, 0, 131072));
    CHECK(geomaris_geo_delta_lat_q(0, 65536, &geo) && geo == 65536);
    CHECK(geomaris_geo_delta_lon_q(0, 65536) == 65536);
    CHECK(geomaris_geo_lon_wrap_q(65536) == 65536);
    CHECK(geomaris_lut_linear_error_i32(slopes, 3, &error));
    CHECK(geomaris_lut_merge_segments_u32(x, y, 3, indices, 3, &written));
    CHECK(written >= 2 && indices[0] == 0);
    CHECK(geomaris_lut_reduce_points_u32(y, 3, indices, 3, &written));
    CHECK(written >= 2 && indices[0] == 0);
    CHECK(geomaris_nearest_diagonal2_i32(1, 1, &diagonal));
    CHECK(diagonal == 0);
    CHECK(geomaris_polygon_evenodd_contains_i32(square, 4, 5, 5, &inside) && inside);
    CHECK(geomaris_polygon_winding_number_i32(square, 4, 5, 5, &winding) && winding != 0);
    CHECK(geomaris_q_normalize_vector2_experiment(1, 0, &qx, &qy));
    CHECK(qx > 32000 && qy == 0);
    CHECK(geomaris_q_normalize_vector3_experiment(1, 0, 0, &qx, &qy, &qz));
    CHECK(qx > 32000 && qy == 0 && qz == 0);
    CHECK(geomaris_sector_distance_u32(0, UINT32_MAX) == 1);
    CHECK(geomaris_triangle_centroid_i32(0, 0, 3, 0, 0, 3, &cx, &cy));
    CHECK(cx == 1 && cy == 1);
    identity.element[0] = 65536; identity.element[1] = 0;
    identity.element[2] = 0; identity.element[3] = 65536;
    { int32_t translation[2] = {0,0}, world[2] = {131072,196608};
      CHECK(geomaris_world_to_local2_q(&identity, translation, world, 16, local));
      CHECK(local[0] == world[0] && local[1] == world[1]); }
    (void)overlap;
    return 0;
}
