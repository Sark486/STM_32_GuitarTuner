#ifndef TEXT_H
#define TEXT_H

#include <stddef.h>
#include <stdint.h>

#define TEXT_FONT_PX                     8U
#define TEXT_BYTES_PER_PIXEL             2U
#define TEXT_HEIGHT_PX(scale)            (TEXT_FONT_PX * (scale))
// length is strlen
#define TEXT_WIDTH_PX(length, scale)     ((length) * TEXT_FONT_PX * (scale))
#define TEXT_BUFFER_BYTES(length, scale) (TEXT_WIDTH_PX(length, scale) * TEXT_HEIGHT_PX(scale) * TEXT_BYTES_PER_PIXEL)

// returns true when a out was written; *out is not changed when returned false
// returns false if 0 scale, empty string, or an out buffer is too small
// out and string must not be null
// output: TEXT_WIDTH_PX(length, scale) x TEXT_HEIGHT_PX(scale) pixels, row-major, top to bottom, left to right.
// out_size is in bytes
// foreground and background are RGB565 colors
// pixel format: 2 bytes per pixel, high byte first
bool text_render(const char *string, uint8_t scale, uint16_t foreground, uint16_t background, uint8_t *out,
                 size_t out_size);

#endif /* TEXT_H */
