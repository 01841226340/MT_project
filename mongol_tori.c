#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "driver/gpio.h"

#define MOTOR_RPWM  18
#define MOTOR_LPWM  19
#define MOTOR_EN    21

void app_main(void) {
    // 1. Enable Motor Driver
    gpio_set_direction(MOTOR_EN, GPIO_MODE_OUTPUT);
    gpio_set_level(MOTOR_EN, 1);

    // 2. Setup PWM Timer
    ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = 5000,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ledc_timer_config(&timer);

    // 3. Setup PWM Channel
    ledc_channel_config_t channel = {
        .gpio_num = MOTOR_RPWM,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0
    };
    ledc_channel_config(&channel);

    printf("Motor Started!\n");
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 512); // 50% Speed
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
}