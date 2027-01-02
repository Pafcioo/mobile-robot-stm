#ifndef FILTER
#define FILTER

#include "main.h"
#include "arm_math.h"
#include <stdbool.h>

typedef struct{
    arm_biquad_casd_df1_inst_f32 iir_inst;
    float32_t iir_state[4];
    bool first_meas;
} Filter;

void filter_init(Filter* filter);

uint16_t update_meas(Filter* filter, uint16_t meas);

#endif