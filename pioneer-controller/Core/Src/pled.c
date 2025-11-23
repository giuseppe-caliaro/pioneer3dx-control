#include "pled.h"

static TIM_HandleTypeDef *pled_htim;
static uint32_t pled_ch;
static uint8_t state = 0; // 0=red, 1=orange, 2=green

void PLED_Init(TIM_HandleTypeDef *htim, uint32_t channel)
{
    pled_htim = htim;
    pled_ch = channel;

    HAL_TIM_PWM_Start(pled_htim, pled_ch);
    __HAL_TIM_SET_COMPARE(pled_htim, pled_ch, 0);
}

void PLED_Update(float vin)
{
    uint32_t duty = 0;
    uint32_t arr = pled_htim->Instance->ARR;

    switch (state)
    {
        case 0: // currently red
            if (vin > PLED_RED_OFF)
                state = 1; // switch to orange
            break;
        case 1: // currently orange
            if (vin <= PLED_RED_ON)
                state = 0; // switch to red
            else if (vin >= PLED_ORANGE_OFF)
                state = 2; // switch to green
            break;
        case 2: // currently green
            if (vin < PLED_ORANGE_ON)
                state = 1; // switch to orange
            break;
    }

    // Set PWM duty based on state
    if (state == 0)       duty = 0;
    else if (state == 1)  duty = arr / 2;
    else if (state == 2)  duty = arr;

    __HAL_TIM_SET_COMPARE(pled_htim, pled_ch, duty);
}
