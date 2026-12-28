#include "strokes.h"

static int16_t s_stroke_width = 12;

void set_stroke_width(int16_t width) {
  s_stroke_width = width;
}

static void prv_draw_stroke(GContext *ctx, GRect bounds, Stroke s) {
  const int16_t half = s_stroke_width / 2;
  const int16_t offset_y = (bounds.size.h - DRAWING_HEIGHT) / 2;
  const GRect box = GRect(
    s.x1 - half,
    s.y1 - half + offset_y,
    (s.x2 - s.x1) + s_stroke_width,
    (s.y2 - s.y1) + s_stroke_width
  );
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_rect(ctx, box, half, GCornersAll);
}

void draw_stroke_and_reflection(GContext *ctx, GRect bounds, Stroke s) {
  const int16_t w = bounds.size.w;
  const Stroke reflection = {w - s.x2, s.y1, w - s.x1, s.y2};
  prv_draw_stroke(ctx, bounds, s);
  prv_draw_stroke(ctx, bounds, reflection);
}
