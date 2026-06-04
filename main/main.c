#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"

#include "ws2812_spi.h"

//====================================================
// Configuration
//====================================================

#define WS2812_GPIO       GPIO_NUM_5
#define WS2812_LED_COUNT  2

//====================================================
// Driver Object
//====================================================

static ws2812_t led_strip;

//====================================================
// Main Application
//====================================================

void app_main(void)
{
    ESP_LOGI("MAIN", "Starting WS2812 SPI Driver");

    //------------------------------------------------
    // Initialize Driver
    //------------------------------------------------

    ESP_ERROR_CHECK(
        ws2812_init(
            &led_strip,
            SPI2_HOST,
            WS2812_GPIO,
            WS2812_LED_COUNT
        )
    );

    //------------------------------------------------
    // Clear LEDs Initially
    //------------------------------------------------

    ESP_ERROR_CHECK(
        ws2812_clear(&led_strip)
    );

    vTaskDelay(pdMS_TO_TICKS(500));

    //------------------------------------------------
    // Chasing RGB Pattern
    //------------------------------------------------

    while (1)
    {
        //--------------------------------------------
        // LED1 RED
        //--------------------------------------------

        ws2812_set_pixel(&led_strip, 0, 255, 0, 0);
        ws2812_set_pixel(&led_strip, 1, 0, 0, 0);

        ws2812_refresh(&led_strip);

        vTaskDelay(pdMS_TO_TICKS(200));

        //--------------------------------------------
        // LED2 RED
        //--------------------------------------------

        ws2812_set_pixel(&led_strip, 0, 0, 0, 0);
        ws2812_set_pixel(&led_strip, 1, 255, 0, 0);

        ws2812_refresh(&led_strip);

        vTaskDelay(pdMS_TO_TICKS(200));

        //--------------------------------------------
        // LED1 GREEN
        //--------------------------------------------

        ws2812_set_pixel(&led_strip, 0, 0, 255, 0);
        ws2812_set_pixel(&led_strip, 1, 0, 0, 0);

        ws2812_refresh(&led_strip);

        vTaskDelay(pdMS_TO_TICKS(200));

        //--------------------------------------------
        // LED2 GREEN
        //--------------------------------------------

        ws2812_set_pixel(&led_strip, 0, 0, 0, 0);
        ws2812_set_pixel(&led_strip, 1, 0, 255, 0);

        ws2812_refresh(&led_strip);

        vTaskDelay(pdMS_TO_TICKS(200));

        //--------------------------------------------
        // LED1 BLUE
        //--------------------------------------------

        ws2812_set_pixel(&led_strip, 0, 0, 0, 255);
        ws2812_set_pixel(&led_strip, 1, 0, 0, 0);

        ws2812_refresh(&led_strip);

        vTaskDelay(pdMS_TO_TICKS(200));

        //--------------------------------------------
        // LED2 BLUE
        //--------------------------------------------

        ws2812_set_pixel(&led_strip, 0, 0, 0, 0);
        ws2812_set_pixel(&led_strip, 1, 0, 0, 255);

        ws2812_refresh(&led_strip);

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}