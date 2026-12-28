#pragma once
#include <pebble.h>

#define RORSCHACH_BASE_WIDTH    200
#define RORSCHACH_BASE_HEIGHT   200
#define RORSCHACH_STROKE_WIDTH  16
#define RORSCHACH_STROKE_RADIUS 8

typedef struct {
  int16_t v1;          // y1 (vertical), x1 (horizontal), x (rect)
  int16_t v2;          // y2 (vertical), x2 (horizontal), y (rect)
  int16_t c;           // x (vertical), y (horizontal)
  int16_t w;           // width (rect)
  int16_t h;           // height (rect)
  bool is_vertical;
  bool is_rectangle;
} RorschachSegment;

typedef struct {
  const RorschachSegment *segments;
  size_t count;
} RorschachDigitData;

void rorschach_draw_digit(GContext *ctx, GRect bounds, RorschachDigitData digit, bool is_hour);
// Joins the open ends of different digits when they are close to each other, and the vertical
// open ends of the outer column with the stroke they point at
void rorschach_join_open_ends(GContext *ctx, GRect bounds, const RorschachDigitData *const *digits,
                              const bool *is_hour, size_t count);
// Draws a rounded box around the line or area from (x1, y1) to (x2, y2), and its reflection
void rorschach_draw_box(GContext *ctx, GRect bounds, int16_t x1, int16_t y1, int16_t x2, int16_t y2);
void rorschach_draw_centered_grid(GContext *ctx, GRect bounds, int16_t step);
void rorschach_set_stroke_width(int16_t width);
void rorschach_set_bold_layout(bool enabled);
