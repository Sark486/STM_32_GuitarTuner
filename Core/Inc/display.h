#ifndef DISPLAY_H
#define DISPLAY_H

#include "stm32f4xx_hal.h" // IWYU pragma: keep
#include <stddef.h>

// ST7789 240x320 TFT over SPI.
// One instance; the SPI handle is kept inside the module.
// Call order: display_init, display_fill, display_on.

// panel size in pixels, portrait mode
#define DISPLAY_WIDTH           240U
#define DISPLAY_HEIGHT          320U

// RGB565 colors
#define DISPLAY_WHITE           0xFFFFU
#define DISPLAY_BLACK           0x0000U
#define DISPLAY_BLUE            0x001FU
#define DISPLAY_RED             0xF800U
#define DISPLAY_MAGENTA         0xF81FU
#define DISPLAY_GREEN           0x07E0U

// hardware reset, sleep out, RGB565, portrait mode, inversion on; the display output stays off
// returns false if hspi is null or an SPI transfer fails
bool display_init(SPI_HandleTypeDef *hspi);

// fills the whole screen with an RGB565 color
// returns false if display_init was not called or an SPI transfer fails
bool display_fill(uint16_t color);

// fills the rectangle with an RGB565 color
// x, y - top left corner coordinates
// w, h - width and height of the rectangle
// returns false if display_init was not called or an SPI transfer fails
bool display_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);

// draws a buffer of pixels into the rectangle
// x, y - top left corner coordinates
// w, h - width and height of the rectangle
// pixels - w x h pixels, row-major, top to bottom, left to right; RGB565, 2 bytes per pixel, high byte first
// pixels_size - size of pixels in bytes, at least w * h * 2
// returns false if display_init was not called, pixels_size is too small or an SPI transfer fails
bool display_draw_buffer(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint8_t *pixels, size_t pixels_size);

// turns the display output on, call after the first display_fill
// returns false if display_init was not called or the SPI transfer fails
bool display_on(void);

#endif /* DISPLAY_H */