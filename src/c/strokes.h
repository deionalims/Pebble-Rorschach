#pragma once
#include <pebble.h>

// The digits are drawn for a 200 x 200 screen, centered vertically on taller ones
#define DRAWING_WIDTH  200
#define DRAWING_HEIGHT 200

// A stroke goes from its top left corner (x1, y1) to its bottom right corner (x2, y2):
//   same x      = vertical line
//   same y      = horizontal line
//   both differ = filled block
// These are the coordinates of the middle of the line: the thickness is added when drawing.
typedef struct {
  int16_t x1, y1, x2, y2;
} Stroke;

void set_stroke_width(int16_t width);  // even number

// Every stroke is drawn twice, to make the picture symmetrical
void draw_stroke_and_reflection(GContext *ctx, GRect bounds, Stroke stroke);

void draw_debug_grid(GContext *ctx, GRect bounds, int16_t step);
