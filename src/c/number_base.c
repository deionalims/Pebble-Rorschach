#include "number_base.h"

static void prv_draw_round_rect(GContext *ctx, int16_t x, int16_t y, int16_t w, int16_t h) {
  graphics_fill_rect(ctx, GRect(x, y, w, h), RORSCHACH_STROKE_RADIUS, GCornersAll);
}

static void prv_draw_h_stroke(GContext *ctx, int16_t x1, int16_t x2, int16_t y, int16_t offset_y) {
  const int16_t half = RORSCHACH_STROKE_WIDTH / 2;
  prv_draw_round_rect(
    ctx,
    x1 - half,
    offset_y + y - half,
    (x2 - x1) + RORSCHACH_STROKE_WIDTH,
    RORSCHACH_STROKE_WIDTH
  );
}

static void prv_draw_v_stroke(GContext *ctx, int16_t y1, int16_t y2, int16_t x, int16_t offset_y) {
  const int16_t half = RORSCHACH_STROKE_WIDTH / 2;
  prv_draw_round_rect(
    ctx,
    x - half,
    offset_y + y1 - half,
    RORSCHACH_STROKE_WIDTH,
    (y2 - y1) + RORSCHACH_STROKE_WIDTH
  );
}

static void prv_draw_rect_seg(GContext *ctx, int16_t x, int16_t y, int16_t w, int16_t h, int16_t offset_y) {
  const int16_t half = RORSCHACH_STROKE_WIDTH / 2;
  prv_draw_round_rect(
    ctx,
    x - half,
    offset_y + y - half,
    w + 2 * half,
    h + 2 * half
  );
}

void rorschach_draw_digit(GContext *ctx, GRect bounds, RorschachDigitData digit, bool is_hour) {
  const int16_t w = bounds.size.w;                                  // 200 sur emery
  const int16_t cx = w / 2;                                         // 100 sur emery
  const int16_t offset_y = (bounds.size.h - RORSCHACH_BASE_HEIGHT) / 2; // +14 px sur emery

  graphics_context_set_fill_color(ctx, GColorBlack);

  for (size_t i = 0; i < digit.count; i++) {
    const RorschachSegment s = digit.segments[i];

    if (s.is_rectangle) {
      prv_draw_rect_seg(ctx, s.v1, s.v2, s.w, s.h, offset_y);
      if (is_hour) {
        prv_draw_rect_seg(ctx, cx - (s.v1 - cx) - s.w, s.v2, s.w, s.h, offset_y);
      } else {
        prv_draw_rect_seg(ctx, cx + (cx - s.v1 - s.w), s.v2, s.w, s.h, offset_y);
      }
    } else if (s.is_vertical) {
      prv_draw_v_stroke(ctx, s.v1, s.v2, s.c, offset_y);
      if (is_hour) {
        prv_draw_v_stroke(ctx, s.v1, s.v2, cx - (s.c - cx), offset_y);
      } else {
        prv_draw_v_stroke(ctx, s.v1, s.v2, cx + (cx - s.c), offset_y);
      }
    } else {
      prv_draw_h_stroke(ctx, s.v1, s.v2, s.c, offset_y);
      if (is_hour) {
        prv_draw_h_stroke(
          ctx,
          cx - (s.v1 - cx) - (s.v2 - s.v1),
          cx - (s.v2 - cx) + (s.v2 - s.v1),
          s.c,
          offset_y
        );
      } else {
        prv_draw_h_stroke(
          ctx,
          w - s.v1 - (s.v2 - s.v1),
          w - s.v2 + (s.v2 - s.v1),
          s.c,
          offset_y
        );
      }
    }
  }
}

void rorschach_draw_centered_grid(GContext *ctx, GRect bounds, int16_t step) {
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