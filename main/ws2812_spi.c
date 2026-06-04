#include "ws2812_spi.h"

#include <stdlib.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/spi_master.h"
#include "esp_log.h"
#include "esp_rom_sys.h"

static const char *TAG = "WS2812_SPI";

//====================================================
// WS2812 SPI Encoding
//
// WS2812 Bit -> SPI Bits
//
// 1 -> 110
// 0 -> 100
//
// SPI Clock = 2.5MHz
//====================================================

#define WS2812_SPI_FREQ_HZ (2500000)

// Encoded patterns
#define WS2812_BIT_1            0b110
#define WS2812_BIT_0            0b100

// 24 bits per LED
#define WS2812_BITS_PER_LED     24

// Each WS2812 bit becomes 3 SPI bits
#define SPI_BITS_PER_WS2812_BIT 3

// Total SPI bits per LED
#define SPI_BITS_PER_LED \
    (WS2812_BITS_PER_LED * SPI_BITS_PER_WS2812_BIT)

// Total SPI bytes per LED
#define SPI_BYTES_PER_LED \
    (SPI_BITS_PER_LED / 8)

//====================================================
// Internal Pixel Buffer
//====================================================

static uint8_t *pixel_buffer = NULL;

//====================================================
// Helper Function
// Write single encoded bit into SPI buffer
//====================================================

static void ws2812_encode_byte(
    uint8_t byte,
    uint8_t *buffer,
    uint32_t *bit_pos
)
{
    for (int i = 7; i >= 0; i--)
    {
        uint8_t ws_bit = (byte >> i) & 0x01;

        uint8_t pattern =
            ws_bit ? WS2812_BIT_1 : WS2812_BIT_0;

        for (int j = 2; j >= 0; j--)
        {
            uint8_t spi_bit = (pattern >> j) & 0x01;

            uint32_t byte_index = (*bit_pos) / 8;
            uint32_t bit_index  = 7 - ((*bit_pos) % 8);

            if (spi_bit)
            {
                buffer[byte_index] |= (1 << bit_index);
            }

            (*bit_pos)++;
        }
    }
}

//====================================================
// Initialize Driver
//====================================================

esp_err_t ws2812_init(
    ws2812_t *dev,
    spi_host_device_t spi_host,
    gpio_num_t data_gpio,
    uint16_t led_count
)
{
    if (dev == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    memset(dev, 0, sizeof(ws2812_t));

    dev->led_count = led_count;

    //------------------------------------------------
    // Allocate Pixel Buffer
    //------------------------------------------------

    pixel_buffer = calloc(
        led_count * 3,
        sizeof(uint8_t)
    );

    if (pixel_buffer == NULL)
    {
        return ESP_ERR_NO_MEM;
    }

    //------------------------------------------------
    // Allocate Encoded SPI Buffer
    //------------------------------------------------

    dev->encoded_buffer_size =
        led_count * SPI_BYTES_PER_LED;

    dev->encoded_buffer = calloc(
        dev->encoded_buffer_size,
        sizeof(uint8_t)
    );

    if (dev->encoded_buffer == NULL)
    {
        free(pixel_buffer);

        return ESP_ERR_NO_MEM;
    }

    //------------------------------------------------
    // SPI Bus Configuration
    //------------------------------------------------

    spi_bus_config_t buscfg = {
        .mosi_io_num = data_gpio,
        .miso_io_num = -1,
        .sclk_io_num = -1,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = dev->encoded_buffer_size,
    };

    ESP_ERROR_CHECK(
        spi_bus_initialize(
            spi_host,
            &buscfg,
            SPI_DMA_CH_AUTO
        )
    );

    //------------------------------------------------
    // SPI Device Configuration
    //------------------------------------------------

    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = WS2812_SPI_FREQ_HZ,
        .mode = 0,
        .spics_io_num = -1,
        .queue_size = 1,
    };

    ESP_ERROR_CHECK(
        spi_bus_add_device(
            spi_host,
            &devcfg,
            &dev->spi
        )
    );

    ESP_LOGI(TAG, "WS2812 Driver Initialized");

    return ESP_OK;
}

//====================================================
// Set Pixel Color
//====================================================

esp_err_t ws2812_set_pixel(
    ws2812_t *dev,
    uint16_t index,
    uint8_t red,
    uint8_t green,
    uint8_t blue
)
{
    if (index >= dev->led_count)
    {
        return ESP_ERR_INVALID_ARG;
    }

    //------------------------------------------------
    // WS2812 uses GRB order
    //------------------------------------------------

    uint32_t base = index * 3;

    pixel_buffer[base + 0] = green;
    pixel_buffer[base + 1] = red;
    pixel_buffer[base + 2] = blue;

    return ESP_OK;
}

//====================================================
// Encode + Transmit
//====================================================

esp_err_t ws2812_refresh(
    ws2812_t *dev
)
{
    memset(
        dev->encoded_buffer,
        0,
        dev->encoded_buffer_size
    );

    //------------------------------------------------
    // Encode Pixels
    //------------------------------------------------

    uint32_t bit_pos = 0;

    for (uint32_t i = 0;
         i < (dev->led_count * 3);
         i++)
    {
        ws2812_encode_byte(
            pixel_buffer[i],
            dev->encoded_buffer,
            &bit_pos
        );
    }

    //------------------------------------------------
    // SPI Transaction
    //------------------------------------------------

    spi_transaction_t t = {
        .length =
            dev->encoded_buffer_size * 8,
        .tx_buffer =
            dev->encoded_buffer,
    };

    esp_err_t ret =
        spi_device_transmit(
            dev->spi,
            &t
        );

    //------------------------------------------------
    // Reset Pulse
    //------------------------------------------------

    esp_rom_delay_us(300);

    return ret;
}

//====================================================
// Clear LEDs
//====================================================

esp_err_t ws2812_clear(
    ws2812_t *dev
)
{
    memset(
        pixel_buffer,
        0,
        dev->led_count * 3
    );

    return ws2812_refresh(dev);
}

//====================================================
// Deinitialize Driver
//====================================================

void ws2812_deinit(
    ws2812_t *dev
)
{
    if (dev == NULL)
    {
        return;
    }

    if (dev->spi)
    {
        spi_bus_remove_device(dev->spi);
    }

    free(dev->encoded_buffer);

    free(pixel_buffer);

    ESP_LOGI(TAG, "WS2812 Driver Deinitialized");
}