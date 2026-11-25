#include "geomaris/geomaris_classify_manhattan_small_i32.h"

#include <stddef.h>

static uint64_t abs_difference_i32(int32_t left, int32_t right)
{
    int64_t difference = (int64_t)left - (int64_t)right;
    return difference < 0 ? (uint64_t)(-difference) : (uint64_t)difference;
}

bool geomaris_classify_manhattan_small_i32(
    const int32_t *sample, const int32_t *centers,
    uint8_t center_count, uint8_t dimension, uint8_t *class_index)
{
    uint8_t class_id;
    uint8_t feature;
    uint8_t best_id = 0u;
    uint64_t best_distance = 0u;

    if (sample == NULL || centers == NULL || class_index == NULL ||
        center_count == 0u ||
        center_count > GEOMARIS_CLASSIFY_MANHATTAN_SMALL_MAX_CLASSES ||
        dimension == 0u ||
        dimension > GEOMARIS_CLASSIFY_MANHATTAN_SMALL_MAX_DIMENSION) {
        return false;
    }

    for (class_id = 0u; class_id < center_count; ++class_id) {
        uint64_t distance = 0u;
        for (feature = 0u; feature < dimension; ++feature) {
            size_t center_index = (size_t)class_id * (size_t)dimension +
                                  (size_t)feature;
            distance += abs_difference_i32(sample[feature],
                                           centers[center_index]);
        }
        if (class_id == 0u || distance < best_distance) {
            best_distance = distance;
            best_id = class_id;
        }
    }

    *class_index = best_id;
    return true;
}
