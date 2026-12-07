#ifndef FACE_H
#define FACE_H

#include <stdint.h>

// Tuner face: note name and cents on the display, white on black.
// Call order: display_init, face_init, then face_show_note / face_show_blank for every result.
// A region is redrawn only when its text changes.

// fills the screen black and turns the display output on
// returns false if a display call fails
bool face_init(void);

// shows the note name and the cents rounded to whole cents; name must not be null
// returns false if a redraw fails
bool face_show_note(const char *name, float cents);

// clears the note and the cents
// returns false if a redraw fails
bool face_show_blank(void);

#endif /* FACE_H */
