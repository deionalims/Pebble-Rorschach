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

void draw_debug_grid(GContext *ctx, GRect bounds, int16_t step) {
  const int16_t w = bounds.size.w;
  const int16_t h = bounds.size.h;
  const int16_t cx = w / 2;
  const int16_t cy = h / 2;

  graphics_context_set_stroke_color(ctx, GColorLightGray);
  graphics_context_set_stroke_width(ctx, 1);

  for (int16_t dx = step; cx - dx >= 0 || cx + dx < w; dx += step) {
    if (cx - dx >= 0) {
      graphics_draw_line(ctx, GPoint(cx - dx, 0), GPoint(cx - dx, h - 1));
    }
    if (cx + dx < w) {
      graphics_draw_line(ctx, GPoint(cx + dx, 0), GPoint(cx + dx, h - 1));
    }
  }

  for (int16_t dy = step; cy - dy >= 0 || cy + dy < h; dy += step) {
    if (cy - dy >= 0) {
      graphics_draw_line(ctx, GPoint(0, cy - dy), GPoint(w - 1, cy - dy));
    }
    if (cy + dy < h) {
      graphics_draw_line(ctx, GPoint(0, cy + dy), GPoint(w - 1, cy + dy));
    }
  }

  graphics_context_set_stroke_color(ctx, GColorRed);
  graphics_draw_line(ctx, GPoint(cx, 0), GPoint(cx, h - 1));
  graphics_draw_line(ctx, GPoint(0, cy), GPoint(w - 1, cy));
}
