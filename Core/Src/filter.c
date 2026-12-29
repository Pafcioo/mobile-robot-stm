#include "filter.h"

static const float32_t iir_coeffs[5] = {0.34f, 0.0f, 0.0f, 0.66f, 0.0f};

void filter_init(Filter* filter)
{
    arm_biquad_cascade_df1_init_f32(&filter->iir_inst, 1, iir_coeffs, filter->iir_state);
    filter->first_meas = true;
}

uint16_t update_meas(Filter* filter, uint16_t meas)
{
    if(filter->first_meas)
    {   
        for (uint8_t i = 0; i < 4; i++)
        {
            filter->iir_state[i] = (float32_t)meas;
        }
        filter->first_meas = false;
    }
    float32_t x = meas;
    float32_t y = 0.0f;
    arm_biquad_cascade_df1_f32(&filter->iir_inst, &x, &y, 1);
    return (uint16_t)(y + 0.5f);
}