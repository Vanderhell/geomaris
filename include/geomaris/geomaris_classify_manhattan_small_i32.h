#ifndef GEOMARIS_GEOMARIS_CLASSIFY_MANHATTAN_SMALL_I32_H
#define GEOMARIS_GEOMARIS_CLASSIFY_MANHATTAN_SMALL_I32_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

#define GEOMARIS_CLASSIFY_MANHATTAN_SMALL_MAX_CLASSES 8u
#define GEOMARIS_CLASSIFY_MANHATTAN_SMALL_MAX_DIMENSION 8u

/*
 * Select the nearest row-major int32 centroid by exact Manhattan distance.
 * Counts and dimension must be in 1..8. Equal distances choose the lowest
 * centroid index. False on invalid arguments and preserve *class_index.
 */
bool geomaris_classify_manhattan_small_i32(
    const int32_t *sample, const int32_t *centers,
    uint8_t center_count, uint8_t dimension, uint8_t *class_index);

#ifdef __cplusplus
}
#endif
#endif
