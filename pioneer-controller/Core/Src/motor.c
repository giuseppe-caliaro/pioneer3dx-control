#include "motor.h"

void Motor_Init(Motor_t *motor) {
    motor->max_dutycycle = motor->pwm_timer->Instance->ARR;
    __HAL_TIM_SET_COMPARE(motor->pwm_timer, motor->pwm_channel, 0);
    Motor_SetSpeed(motor, 0);}

void Motor_SetSpeed(Motor_t *motor, int32_t duty_cycle) {
    if (duty_cycle >= 0) {
        HAL_GPIO_WritePin(motor->dir_gpio_port, motor->dir_pin, GPIO_PIN_RESET); //Direction pin = FORWARD
        if (duty_cycle > motor->max_dutycycle) duty_cycle = motor->max_dutycycle;
        __HAL_TIM_SET_COMPARE(motor->pwm_timer, motor->pwm_channel, duty_cycle);
    } else {
        HAL_GPIO_WritePin(motor->dir_gpio_port, motor->dir_pin, GPIO_PIN_SET); //Direction pin = BACKWARD
        if (-duty_cycle > motor->max_dutycycle) duty_cycle = -motor->max_dutycycle;
        else duty_cycle = -duty_cycle;
        __HAL_TIM_SET_COMPARE(motor->pwm_timer, motor->pwm_channel, duty_cycle);
    }
}

void Motor_Brake(Motor_t *motor) {
    __HAL_TIM_SET_COMPARE(motor->pwm_timer, motor->pwm_channel, 0);
}

void Motor_Enable(Motor_t *motor) {
    HAL_TIM_PWM_Start(motor->pwm_timer, motor->pwm_channel);
    motor->active = true;
}

void Motor_Disable(Motor_t *motor) {
    HAL_TIM_PWM_Stop(motor->pwm_timer, motor->pwm_channel);
    motor->active = false;
}

void Motor_Coast(Motor_t *motor) {
}
