#ifndef MOTOR_H
#define MOTOR_H

#include "main.h"
#include "stdbool.h"

typedef struct {
    GPIO_TypeDef *dir_gpio_port;
    uint16_t dir_pin;
    TIM_HandleTypeDef *pwm_timer;
    uint32_t pwm_channel;
    uint32_t max_dutycycle;
    bool active;
} Motor_t;

void Motor_Init(Motor_t *motor);
void Motor_SetSpeed(Motor_t *motor, int32_t duty_cycle);
void Motor_Brake(Motor_t *motor);
void Motor_Coast(Motor_t *motor);
void Motor_Enable(Motor_t *motor);
void Motor_Disable(Motor_t *motor);


#endif
