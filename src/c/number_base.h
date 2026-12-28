#pragma once
#include <pebble.h>

#define RORSCHACH_BASE_WIDTH    200
#define RORSCHACH_BASE_HEIGHT   200
#define RORSCHACH_STROKE_WIDTH  16
#define RORSCHACH_STROKE_RADIUS 8

// A stroke goes from its top left corner (x1, y1) to its bottom right corner (x2, y2):
//   same x      = vertical line
//   same y      = horizontal line
//   both differ = filled block
// These are the coordinates of the middle of the line: the thickness is added when drawing.
typedef struct {
  int16_t x1, y1, x2, y2;
} Stroke;

typedef struct {
  const Stroke *strokes;
  size_t count;
} Digit;

void rorschach_draw_digit(GContext *ctx, GRect bounds, const Digit *digit, bool is_hour);
// Joins the open ends of different digits when they are close to each other, and the vertical
// open ends of the outer column with the stroke they point at
void rorschach_join_open_ends(GContext *ctx, GRect bounds, const Digit *const *digits,
                              const bool *is_hour, size_t count);
// Every stroke is drawn twice, to make the picture symmetrical
void draw_stroke_and_reflection(GContext *ctx, GRect bounds, Stroke stroke);
void rorschach_draw_centered_grid(GContext *ctx, GRect bounds, int16_t step);
void rorschach_set_stroke_width(int16_t width);
void rorschach_set_bold_layout(bool enabled);
