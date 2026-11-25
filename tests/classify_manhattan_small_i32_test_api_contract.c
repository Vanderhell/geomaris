#include "geomaris/geomaris_classify_manhattan_small_i32.h"

#include <stddef.h>
#include <stdint.h>

int main(void)
{
    int32_t sample[1] = {0};
    int32_t centers[2] = {-1, 1};
    uint8_t class_index = UINT8_C(77);

    if (!geomaris_classify_manhattan_small_i32(sample, centers, 2u, 1u,
                                         &class_index) || class_index != 0u) return 1;
    if (geomaris_classify_manhattan_small_i32(sample, centers, 0u, 1u,
                                        &class_index) || class_index != 0u) return 2;
    if (geomaris_classify_manhattan_small_i32(sample, centers, 2u, 0u,
                                        &class_index) || class_index != 0u) return 3;
    if (geomaris_classify_manhattan_small_i32(sample, centers, 9u, 1u,
                                        &class_index) || class_index != 0u) return 4;
    if (geomaris_classify_manhattan_small_i32(sample, centers, 2u, 9u,
                                        &class_index) || class_index != 0u) return 5;
    if (geomaris_classify_manhattan_small_i32(NULL, centers, 2u, 1u,
                                        &class_index)) return 6;
    if (geomaris_classify_manhattan_small_i32(sample, NULL, 2u, 1u,
                                        &class_index)) return 7;
    if (geomaris_classify_manhattan_small_i32(sample, centers, 2u, 1u, NULL)) return 8;
    return 0;
}
