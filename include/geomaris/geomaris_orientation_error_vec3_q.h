#ifndef GEOMARIS_GEOMARIS_ORIENTATION_ERROR_VEC3_Q_H
#define GEOMARIS_GEOMARIS_ORIENTATION_ERROR_VEC3_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* World-frame shortest rotation vector, Q16.16 radians. Quaternions are
 * scalar-first Q1.30 body-to-world orientations; error = target*conj(current). */
bool geomaris_orientation_error_vec3_q(const int32_t current_q1_30[4],
                                 const int32_t target_q1_30[4],
                                 int32_t error_rad_q16_16[3]);
#ifdef __cplusplus
}
#endif
#endif
