#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "esp_heap_caps.h"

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
// RAM Print Function
//====================================================

static void print_ram_info(void)
{
    size_t free_heap =
        esp_get_free_heap_size();

    size_t min_free_heap =
        esp_get_minimum_free_heap_size();

    size_t internal_heap =
        heap_caps_get_free_size(
            MALLOC_CAP_INTERNAL
        );

    size_t largest_free_block_internal =
        heap_caps_get_largest_free_block(
            MALLOC_CAP_INTERNAL
        );

    ESP_LOGI("RAM", "====================================");

    ESP_LOGI(
        "RAM",
        "Free Heap = %lu",
        (unsigned long)free_heap
    );

    ESP_LOGI(
        "RAM",
        "Minimum Free Heap Ever = %lu",
        (unsigned long)min_free_heap
    );

    ESP_LOGI(
        "RAM",
        "Internal Heap Free = %lu",
        (unsigned long)internal_heap
    );

    ESP_LOGI(
        "RAM",
        "largest_free_block_internal = %lu",
        (unsigned long)largest_free_block_internal
    );

    ESP_LOGI("RAM", "====================================");
}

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
    // Print RAM Info
    //------------------------------------------------

    print_ram_info();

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