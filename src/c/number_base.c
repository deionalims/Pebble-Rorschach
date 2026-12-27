#include "number_base.h"
#include "bold_layout.h"

static int16_t s_stroke_width = RORSCHACH_STROKE_WIDTH;
static bool s_bold_layout = false;

void rorschach_set_stroke_width(int16_t width) {
  s_stroke_width = width;
}

void rorschach_set_bold_layout(bool enabled) {
  s_bold_layout = enabled;
}

static RorschachSegment prv_to_bold_layout(RorschachSegment s, bool is_hour) {
  if (s.is_rectangle) {
    const int16_t x2 = rorschach_bold_x(s.v1 + s.w);
    const int16_t y2 = rorschach_bold_y(s.v2 + s.h, is_hour);
    s.v1 = rorschach_bold_x(s.v1);
    s.v2 = rorschach_bold_y(s.v2, is_hour);
    s.w = x2 - s.v1;
    s.h = y2 - s.v2;
  } else if (s.is_vertical) {
    s.v1 = rorschach_bold_y(s.v1, is_hour);
    s.v2 = rorschach_bold_y(s.v2, is_hour);
    s.c = rorschach_bold_x(s.c);
  } else {
    s.v1 = rorschach_bold_x(s.v1);
    s.v2 = rorschach_bold_x(s.v2);
    s.c = rorschach_bold_y(s.c, is_hour);
  }
  return s;
}

static void prv_draw_round_rect(GContext *ctx, int16_t x, int16_t y, int16_t w, int16_t h) {
  graphics_fill_rect(ctx, GRect(x, y, w, h), s_stroke_width / 2, GCornersAll);
}

static void prv_draw_h_stroke(GContext *ctx, int16_t x1, int16_t x2, int16_t y, int16_t offset_y) {
  const int16_t half = s_stroke_width / 2;
  prv_draw_round_rect(
    ctx,
    x1 - half,
    offset_y + y - half,
    (x2 - x1) + s_stroke_width,
    s_stroke_width
  );
}

static void prv_draw_v_stroke(GContext *ctx, int16_t y1, int16_t y2, int16_t x, int16_t offset_y) {
  const int16_t half = s_stroke_width / 2;
  prv_draw_round_rect(
    ctx,
    x - half,
    offset_y + y1 - half,
    s_stroke_width,
    (y2 - y1) + s_stroke_width
  );
}

static void prv_draw_rect_seg(GContext *ctx, int16_t x, int16_t y, int16_t w, int16_t h, int16_t offset_y) {
  const int16_t half = s_stroke_width / 2;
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
    const RorschachSegment s = s_bold_layout
      ? prv_to_bold_layout(digit.segments[i], is_hour)
      : digit.segments[i];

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