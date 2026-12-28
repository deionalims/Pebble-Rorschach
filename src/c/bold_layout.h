#pragma once
#include <pebble.h>

// Layout used when the ink effect is OFF: thicker strokes, with the digits'
// coordinates moved so that the gaps between strokes stay open.
// The files in digits/ keep the original coordinates, used as is with ink ON.

#define BOLD_STROKE_WIDTH 20  // keep it even

void set_bold_layout(bool enabled);

// Where to draw a point of the files in digits/. Without the bold layout, it doesn't move.
GPoint apply_layout(GPoint point, bool is_hour);
