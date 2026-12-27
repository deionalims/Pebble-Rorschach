#pragma once
#include <pebble.h>

// Layout used when the ink effect is OFF: thicker strokes, with the digits'
// coordinates moved so that the gaps between strokes stay open.
// The files in digits/ keep the original coordinates, used as is with ink ON.

#define BOLD_STROKE_WIDTH 20  // keep it even

int16_t rorschach_bold_x(int16_t x);
int16_t rorschach_bold_y(int16_t y, bool is_hour);
