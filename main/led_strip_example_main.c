#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"

#define LED_GPIO 5
#define LED_COUNT 2

void app_main(void)
{
    led_strip_handle_t led_strip;

    led_strip_config_t strip_config = {
        .strip_gpio_num = LED_GPIO,
        .max_leds = LED_COUNT,
    };

    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000,
    };

    ESP_ERROR_CHECK(
        led_strip_new_rmt_device(
            &strip_config,
            &rmt_config,
            &led_strip
        )
    );

    while (1) {

        // LED 0 = RED
        led_strip_set_pixel(led_strip, 0, 50, 0, 0);

        // LED 1 = GREEN
        led_strip_set_pixel(led_strip, 1, 0, 50, 0);

        led_strip_refresh(led_strip);

        vTaskDelay(pdMS_TO_TICKS(500));

        led_strip_clear(led_strip);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}