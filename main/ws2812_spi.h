#ifndef WS2812_SPI_H
#define WS2812_SPI_H

#include <stdint.h>
#include <stdbool.h>
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

//----------------------------------------
// WS2812 Color Structure
//----------------------------------------

typedef struct
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;

} ws2812_color_t;

//----------------------------------------
// WS2812 Driver Handle
//----------------------------------------

typedef struct
{
    spi_device_handle_t spi;

    uint16_t led_count;

    uint8_t *encoded_buffer;

    size_t encoded_buffer_size;

} ws2812_t;

//----------------------------------------
// Driver APIs
//----------------------------------------

esp_err_t ws2812_init(
    ws2812_t *dev,
    spi_host_device_t spi_host,
    gpio_num_t data_gpio,
    uint16_t led_count
);

esp_err_t ws2812_set_pixel(
    ws2812_t *dev,
    uint16_t index,
    uint8_t red,
    uint8_t green,
    uint8_t blue
);

esp_err_t ws2812_refresh(
    ws2812_t *dev
);

esp_err_t ws2812_clear(
    ws2812_t *dev
);

void ws2812_deinit(
    ws2812_t *dev
);

#ifdef __cplusplus
}
#endif

#endif