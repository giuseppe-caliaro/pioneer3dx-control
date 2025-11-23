#include "encoder.h"

void Encoder_Init(Encoder_t *enc, TIM_HandleTypeDef *htim, float wheel_circ, int ticks_per_rev) {
  enc->timer = htim;
  enc->wheel_circumference = wheel_circ;
  enc->ticks_per_revolution = ticks_per_rev;
  enc->ticks = 0;
  enc->previous_millis = 0;
  enc->current_millis = 0;
}

void Encoder_Setup(Encoder_t *enc) {
  HAL_TIM_Encoder_Start(enc->timer, TIM_CHANNEL_ALL);
  Encoder_ResetCount(enc);
  enc->previous_millis = 0;
  enc->current_millis = HAL_GetTick();
}

int Encoder_GetCount(Encoder_t *enc) {
  return (int)__HAL_TIM_GET_COUNTER(enc->timer) - (enc->timer->Init.Period / 2);
}

void Encoder_ResetCount(Encoder_t *enc) {
  __HAL_TIM_SET_COUNTER(enc->timer, enc->timer->Init.Period / 2);
}

void Encoder_UpdateValues(Encoder_t *enc) {
  enc->previous_millis = enc->current_millis;
  enc->current_millis = HAL_GetTick();
  enc->ticks = Encoder_GetCount(enc);
  Encoder_ResetCount(enc);
}

float Encoder_GetMeters(Encoder_t *enc) {
  return ((float)(enc->ticks) * enc->wheel_circumference) / enc->ticks_per_revolution;
}

float Encoder_GetLinearVelocity(Encoder_t *enc) {
  Encoder_UpdateValues(enc);
  float delta_ms = (float)(enc->current_millis - enc->previous_millis);
  if (delta_ms == 0) return 0.0f;
  return Encoder_GetMeters(enc) / (delta_ms / 1000.0f);
}
