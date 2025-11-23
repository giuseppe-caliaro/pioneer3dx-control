#ifndef PLED_H
#define PLED_H

#include "main.h"
#include "def.h"

void PLED_Init(TIM_HandleTypeDef *htim, uint32_t channel);
void PLED_Update(float vin);

#endif // PLED_H
