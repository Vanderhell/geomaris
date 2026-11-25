#ifndef GEOMARIS_GEOMARIS_QUAT_INTEGRATE_GYRO_Q_H
#define GEOMARIS_GEOMARIS_QUAT_INTEGRATE_GYRO_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Body-frame gyro in Q16.16 radians/second, dt in microseconds (<=100 ms). */
bool geomaris_quat_integrate_gyro_q(const int32_t orientation_q1_30[4],
                              const int32_t gyro_rad_s_q16_16[3],uint32_t dt_us,
                              int32_t output_q1_30[4]);
#ifdef __cplusplus
}
#endif
#endif
