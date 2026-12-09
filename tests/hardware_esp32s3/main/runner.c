#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include "geomaris/geomaris_vector_angle3_q.h"
#include "geomaris/geomaris_matrix3_scale_q.h"
#include "geomaris/geomaris_matrix3_transpose_q.h"
#include "geomaris/geomaris_vector_clamp_mag3_q.h"
#include "geomaris/geomaris_vector_cosine3_q.h"
#ifdef HW_PROFILE_MODE
#include "geomaris/geomaris_angle_distance_q.h"
#include "geomaris/geomaris_vector_angle2_q.h"
#include "geomaris/geomaris_vector_cosine2_q.h"
#endif
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_8(void);
static int invoke_8(void) { return hw_test_8(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
int hw_test_10(void);
static int invoke_10(void) { return hw_test_10(); }
int hw_test_11(void);
static int invoke_11(void) { return hw_test_11(); }
int hw_test_12(void);
static int invoke_12(void) { return hw_test_12(); }
int hw_test_13(void);
static int invoke_13(void) { return hw_test_13(); }
int hw_test_14(void);
static int invoke_14(void) { return hw_test_14(); }
int hw_test_15(void);
static int invoke_15(void) { return hw_test_15(); }
int hw_test_16(void);
static int invoke_16(void) { return hw_test_16(); }
int hw_test_17(void);
static int invoke_17(void) { return hw_test_17(); }
int hw_test_18(void);
static int invoke_18(void) { return hw_test_18(); }
int hw_test_19(void);
static int invoke_19(void) { return hw_test_19(); }
int hw_test_20(void);
static int invoke_20(void) { return hw_test_20(); }
int hw_test_21(void);
static int invoke_21(void) { return hw_test_21(); }
int hw_test_22(void);
static int invoke_22(void) { return hw_test_22(); }
int hw_test_23(void);
static int invoke_23(void) { return hw_test_23(); }
int hw_test_24(void);
static int invoke_24(void) { return hw_test_24(); }
int hw_test_25(void);
static int invoke_25(void) { return hw_test_25(); }
int hw_test_26(void);
static int invoke_26(void) { return hw_test_26(); }
int hw_test_27(void);
static int invoke_27(void) { return hw_test_27(); }
int hw_test_28(void);
static int invoke_28(void) { return hw_test_28(); }
int hw_test_29(void);
static int invoke_29(void) { return hw_test_29(); }
int hw_test_30(void);
static int invoke_30(void) { return hw_test_30(); }
int hw_test_31(void);
static int invoke_31(void) { return hw_test_31(); }
int hw_test_32(void);
static int invoke_32(void) { return hw_test_32(); }
int hw_test_33(void);
static int invoke_33(void) { return hw_test_33(); }
int hw_test_34(void);
static int invoke_34(void) { return hw_test_34(); }
int hw_test_35(void);
static int invoke_35(void) { return hw_test_35(); }
int hw_test_36(void);
static int invoke_36(void) { return hw_test_36(); }
int hw_test_37(void);
static int invoke_37(void) { return hw_test_37(); }
int hw_test_38(void);
static int invoke_38(void) { return hw_test_38(); }
int hw_test_39(void);
static int invoke_39(void) { return hw_test_39(); }
int hw_test_40(void);
static int invoke_40(void) { return hw_test_40(); }
int hw_test_41(void);
static int invoke_41(void) { return hw_test_41(); }
int hw_test_42(void);
static int invoke_42(void) { return hw_test_42(); }
int hw_test_43(void);
static int invoke_43(void) { return hw_test_43(); }
int hw_test_44(void);
static int invoke_44(void) { return hw_test_44(); }
int hw_test_45(void);
static int invoke_45(void) { return hw_test_45(); }
int hw_test_46(void);
static int invoke_46(void) { return hw_test_46(); }
int hw_test_47(void);
static int invoke_47(void) { return hw_test_47(); }
int hw_test_48(void);
static int invoke_48(void) { return hw_test_48(); }
int hw_test_49(void);
static int invoke_49(void) { return hw_test_49(); }
int hw_test_50(void);
static int invoke_50(void) { return hw_test_50(); }
int hw_test_51(void);
static int invoke_51(void) { return hw_test_51(); }
int hw_test_52(void);
static int invoke_52(void) { return hw_test_52(); }
int hw_test_53(void);
static int invoke_53(void) { return hw_test_53(); }
int hw_test_54(void);
static int invoke_54(void) { return hw_test_54(); }
int hw_test_55(void);
static int invoke_55(void) { return hw_test_55(); }
int hw_test_56(void);
static int invoke_56(void) { return hw_test_56(); }
int hw_test_57(void);
static int invoke_57(void) { return hw_test_57(); }
int hw_test_58(void);
static int invoke_58(void) { return hw_test_58(); }
int hw_test_59(void);
static int invoke_59(void) { return hw_test_59(); }
static const hw_test_case tests[] = {
  { "aabb2_distance2_i32_test_c", invoke_0 },
  { "aabb2_union_i32_test_c", invoke_1 },
  { "aabb3_distance2_i32_test_c", invoke_2 },
  { "aabb3_union_i32_test_c", invoke_3 },
  { "area2_signed_i32_test_c", invoke_4 },
  { "barycentric_interp_triangle_q_test_barycentric", invoke_5 },
  { "binary_bbox_update_i32_test_rm_binary_bbox_update_i32", invoke_6 },
  { "classify_manhattan_small_i32_manhattan_cli", invoke_7 },
  { "classify_manhattan_small_i32_test_api_contract", invoke_8 },
  { "coplanar4_i32_test_c", invoke_9 },
  { "direct_api_smoke_missing", invoke_10 },
  { "feasible_intersection_i32_test_feasible_intersection_i32", invoke_11 },
  { "geomaris_lut_linear_error_i32_differential", invoke_12 },
  { "heading_pitch_from_vec3_q_test", invoke_13 },
  { "incircle2_exact_i32_test_c", invoke_14 },
  { "integer_line_interp_step_i32_test_step", invoke_15 },
  { "lens_radial_r2_q_test_implementation", invoke_16 },
  { "line_side_i32_test_line_side", invoke_17 },
  { "matrix2_condition_hint_q_test_condition_hint", invoke_18 },
  { "matrix2_is_singular_q_test_singular", invoke_19 },
  { "matrix2_scale_q_test_scale", invoke_20 },
  { "matrix2_solve_q_test_solve", invoke_21 },
  { "matrix3_det_q_test_det", invoke_22 },
  { "matrix3_mul_q_test_mul", invoke_23 },
  { "matrix3_scale_q_test_scale", invoke_24 },
  { "matrix3_transpose_q_test_transpose", invoke_25 },
  { "matrix3_vector_q_test_matrix_vector", invoke_26 },
  { "orient2_exact_i32_test_c", invoke_27 },
  { "orientation_error_vec3_q_test", invoke_28 },
  { "pchip_segment_q_counterexample", invoke_29 },
  { "pchip_segment_q_test_candidate", invoke_30 },
  { "point_lex_compare2_i32_test_c", invoke_31 },
  { "polygon_membership_test", invoke_32 },
  { "quat_angle_error_q_test", invoke_33 },
  { "quat_from_euler_q_test", invoke_34 },
  { "quat_integrate_gyro_q_long_run", invoke_35 },
  { "quat_integrate_gyro_q_test", invoke_36 },
  { "quat_inverse_q_test_properties", invoke_37 },
  { "quat_to_axis_angle_q_test_properties", invoke_38 },
  { "quat_to_euler_q_test", invoke_39 },
  { "q_normalize_vector3_differential", invoke_40 },
  { "rotation_matrix3_apply_q_test", invoke_41 },
  { "rotation_matrix3_compose_q_test", invoke_42 },
  { "rotation_matrix3_from_euler_q_test", invoke_43 },
  { "rotation_matrix3_from_quat_q_test", invoke_44 },
  { "rotation_matrix3_orthogonality_hint_q_test", invoke_45 },
  { "sphere_contains3_i32_test_c", invoke_46 },
  { "sphere_overlap3_i32_test_c", invoke_47 },
  { "triangle_centroid_i32_test", invoke_48 },
  { "triangle_contains_edgeaware_i32_test", invoke_49 },
  { "vector_angle2_q_test_angle", invoke_50 },
  { "vector_angle3_q_test_angle3", invoke_51 },
  { "vector_clamp_mag3_q_test_clamp", invoke_52 },
  { "vector_cosine2_q_test_cosine", invoke_53 },
  { "vector_cosine3_q_test_cosine", invoke_54 },
  { "vector_lerp_norm2_q_boundary", invoke_55 },
  { "vector_lerp_norm2_q_test", invoke_56 },
  { "vector_project3_q_test_project", invoke_57 },
  { "vector_reflect3_q_test_reflect", invoke_58 },
  { "vector_reject3_q_test_reject", invoke_59 },
};
void app_main(void) {
  unsigned passed=0u;
  unsigned skipped=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  printf("HW_RUNNING|total=%u\n",total);
  for(unsigned i=0u;i<total;++i){
#ifdef HW_PROFILE_MODE
    /* Targeted trace image: correctness was run separately without hooks. */
    ++skipped;
    continue;
#endif
    const int rc=tests[i].run();
    if(rc==0){++passed;printf("HW_TEST_PASS|index=%u|test=%s\n",i+1u,tests[i].name);}
    else printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc);
  }
#ifdef HW_PROFILE_MODE
  {
    const int16_t a[3]={INT16_C(16384),INT16_C(-8192),INT16_C(4096)};
    const int16_t b[3]={INT16_C(-4096),INT16_C(12288),INT16_C(8192)};
    uint32_t angle=0u;
    volatile uint32_t sink=0u;
    for(unsigned i=0u;i<64u;++i)
      (void)geomaris_vector_angle3_q(a,b,&angle);
    sink=angle;
    (void)sink;
  }
  {
    const int16_t a[3]={INT16_C(20000),INT16_C(-12000),INT16_C(8000)};
    const int16_t b[3]={INT16_C(-10000),INT16_C(18000),INT16_C(4000)};
    int16_t out[3];
    volatile int16_t sink=0;
    for(unsigned i=0u;i<64u;++i){
      (void)geomaris_vector_clamp_mag3_q(a,INT16_C(12000),out);
      (void)geomaris_vector_cosine3_q(a,b,out);
    }
    sink=out[0];
    (void)sink;
  }
  {
    const geomaris_matrix3_q15 matrix={{INT16_C(8192),0,0,0,INT16_C(8192),0,0,0,INT16_C(8192)}};
    geomaris_matrix3_q15 out;
    volatile int sink=0;
    for(unsigned i=0u;i<64u;++i){
      (void)geomaris_matrix3_scale_q(&matrix,INT32_C(16384),15u,&out);
      (void)geomaris_matrix3_transpose_q(&matrix,&out);
    }
    sink=out.element[0];
    (void)sink;
  }
  {
    const int16_t a[2]={INT16_C(20000),INT16_C(-12000)};
    const int16_t b[2]={INT16_C(-10000),INT16_C(18000)};
    uint32_t distance=0u,angle=0u;
    int16_t cosine=0;
    volatile uint32_t sink=0u;
    for(unsigned i=0u;i<64u;++i){
      (void)geomaris_angle_distance_q((int32_t)i*INT32_C(1000),-(int32_t)i*INT32_C(2000),&distance);
      (void)geomaris_vector_angle2_q(a,b,&angle);
      (void)geomaris_vector_cosine2_q(a,b,&cosine);
      sink^=distance^angle^(uint16_t)cosine;
    }
    (void)sink;
  }
#endif
#ifdef HW_PROFILE_MODE
  printf("GEOMARIS_PROFILE_CALLS_DONE|skipped_correctness=%u/%u\n",skipped,total);
#else
  if(passed==total) printf("GEOMARIS_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("GEOMARIS_HW_FAIL|passed=%u/%u\n",passed,total);
#endif
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
