#ifndef ENCODER_H
#define ENCODER_H

#include "main.h"

typedef struct {
  TIM_HandleTypeDef *timer;
  int32_t ticks;
  float wheel_circumference;
  int ticks_per_revolution;
  uint32_t previous_millis;
  uint32_t current_millis;
} Encoder_t;

void Encoder_Init(Encoder_t *enc, TIM_HandleTypeDef *htim, float wheel_circ, int ticks_per_rev);

void Encoder_Setup(Encoder_t *enc);
int Encoder_GetCount(Encoder_t *enc);
void Encoder_ResetCount(Encoder_t *enc);
void Encoder_UpdateValues(Encoder_t *enc);
float Encoder_GetMeters(Encoder_t *enc);
float Encoder_GetLinearVelocity(Encoder_t *enc);

#endif  // ENCODER_H
