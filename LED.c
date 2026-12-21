#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"

#define LED_PIN 5  // GPIO pin connected to the LED

void app_main(void)
{
    // 1. Configure LEDC PWM timer (5 kHz frequency, 10-bit resolution: 0..1023)
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_LOW_SPEED_MODE,
        .duty_resolution  = LEDC_TIMER_10_BIT,
        .timer_num        = LEDC_TIMER_0,
        .freq_hz          = 5000,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ledc_timer_config(&ledc_timer);

    // 2. Bind PWM channel to the target GPIO pin
    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_LOW_SPEED_MODE,
        .channel        = LEDC_CHANNEL_0,
        .timer_sel      = LEDC_TIMER_0,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = LED_PIN,
        .duty           = 0,
        .hpoint         = 0
    };
    ledc_channel_config(&ledc_channel);

    float angle = 0.0f;

    while (1) {
        // 3. Map sine wave (-1..1) to normalized range (0..1) and PWM duty (0..1023)
        float wave = (sinf(angle) + 1.0f) * 0.5f;
        uint32_t duty = (uint32_t)(wave * 1023.0f);

        // 4. Update LED brightness
        ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, duty);
        ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);

        // 5. Advance angle and delay 15 ms for smooth breathing effect
        angle += 0.05f;
        if (angle >= 2.0f * M_PI) {
            angle = 0.0f;
        }

        vTaskDelay(pdMS_TO_TICKS(15));
    }
}
