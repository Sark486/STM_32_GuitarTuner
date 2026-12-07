#include "text.h"
#include "font8x8_basic.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define TEXT_FIRST_UNSUPPORTED_CHAR 128U // the font covers 0x00-0x7F only
#define TEXT_REPLACEMENT_CHAR       ' '  // drawn for anything outside the font

// splits a 16-bit value into two bytes in out, most significant first
static void color_to_bytes(uint16_t value, uint8_t *out)
{
  out[0] = (uint8_t)(value >> 8);
  out[1] = (uint8_t)(value & 0xFFU);
}

bool text_render(const char *string, uint8_t scale, uint16_t foreground, uint16_t background, uint8_t *out,
                 size_t out_size)
{
  size_t length = strlen(string);
  size_t bytes_per_char = TEXT_BUFFER_BYTES(1, scale);
  // scale == 0 is checked before the division, so bytes_per_char can't be 0
  if (length == 0 || scale == 0 || (out_size / bytes_per_char) < length)
  {
    return false;
  }
  uint8_t fg_bytes[2];
  uint8_t bg_bytes[2];
  color_to_bytes(foreground, fg_bytes);
  color_to_bytes(background, bg_bytes);

  // pixels are written in the order the display fills its window - output row 0 across the whole string
  // then row 1 and so on. dst only moves forward
  uint8_t *dst = out;
  for (size_t out_row = 0; out_row < TEXT_HEIGHT_PX(scale); out_row++)
  {
    size_t font_row = out_row / scale; // verical scaling
    for (const char *p = string; *p != '\0'; p++)
    {
      unsigned char code = (unsigned char)*p;
      if (code >= TEXT_FIRST_UNSUPPORTED_CHAR)
      {
        code = TEXT_REPLACEMENT_CHAR;
      }
      uint8_t row_bits = font8x8_basic[code][font_row];

      for (uint8_t font_col = 0; font_col < TEXT_FONT_PX; font_col++)
      {
        const uint8_t *color = ((row_bits >> font_col) & 1U) ? fg_bytes : bg_bytes;
        for (uint8_t repeat = 0; repeat < scale; repeat++) // horizontal scaling
        {
          *dst++ = color[0];
          *dst++ = color[1];
        }
      }
    }
  }

  return true;
}
