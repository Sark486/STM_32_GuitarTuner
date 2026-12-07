#include "face.h"
#include "display.h"
#include "text.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define FACE_NOTE_BLANK  "  " // longest name is "C#"
#define FACE_NOTE_CHARS  (sizeof(FACE_NOTE_BLANK) - 1U)
#define FACE_NOTE_SCALE  8U    // 64 px symbols
#define FACE_NOTE_Y      96U   // needle will be added letter at the bottom
#define FACE_CENTS_BLANK "   " // -50 to +50
#define FACE_CENTS_CHARS (sizeof(FACE_CENTS_BLANK) - 1U)
#define FACE_CENTS_SCALE 4U                                                    // 32 px symbols
#define FACE_CENTS_Y     (FACE_NOTE_Y + (FACE_NOTE_SCALE * TEXT_FONT_PX) + 16) // not end + 16 px gap

static uint8_t face_buffer[TEXT_BUFFER_BYTES(FACE_NOTE_CHARS, FACE_NOTE_SCALE)];
static_assert(TEXT_BUFFER_BYTES(FACE_CENTS_CHARS, FACE_CENTS_SCALE) <= sizeof(face_buffer), "cents don't fit");

// what is on the screen now
static char shown_note[] = FACE_NOTE_BLANK;
static char shown_cents[] = FACE_CENTS_BLANK;

static bool face_draw_text(const char *text, uint8_t scale, uint16_t y)
{
  size_t chars = strlen(text);
  uint16_t w = (uint16_t)TEXT_WIDTH_PX(chars, scale);
  uint16_t h = (uint16_t)TEXT_HEIGHT_PX(scale);
  uint16_t x = (uint16_t)((DISPLAY_WIDTH - w) / 2U);
  return text_render(text, scale, DISPLAY_WHITE, DISPLAY_BLACK, face_buffer, sizeof(face_buffer)) &&
         display_draw_buffer(x, y, w, h, face_buffer, sizeof(face_buffer));
}

static bool face_update(const char *note_text, const char *cents_text)
{
  bool result = true;
  if (strcmp(note_text, shown_note) != 0)
  {
    bool drawn = face_draw_text(note_text, FACE_NOTE_SCALE, FACE_NOTE_Y);
    if (drawn)
    {
      memcpy(shown_note, note_text, sizeof(shown_note));
    }
    result = drawn && result;
  }
  if (strcmp(cents_text, shown_cents) != 0)
  {
    bool drawn = face_draw_text(cents_text, FACE_CENTS_SCALE, FACE_CENTS_Y);
    if (drawn)
    {
      memcpy(shown_cents, cents_text, sizeof(shown_cents));
    }
    result = drawn && result;
  }
  return result;
}

bool face_init(void)
{
  return display_fill(DISPLAY_BLACK) && display_on();
}

bool face_show_note(const char *name, float cents)
{
  char note_text[] = FACE_NOTE_BLANK;
  char cents_text[] = FACE_CENTS_BLANK;
  snprintf(note_text, sizeof(note_text), "%-*s", (int)FACE_NOTE_CHARS, name);                   // "A" -> "A "
  snprintf(cents_text, sizeof(cents_text), "%+*d", (int)FACE_CENTS_CHARS, (int)lroundf(cents)); // 5 -> " +5"
  return face_update(note_text, cents_text);
}

bool face_show_blank(void)
{
  return face_update(FACE_NOTE_BLANK, FACE_CENTS_BLANK);
}
