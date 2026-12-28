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

void rorschach_draw_box(GContext *ctx, GRect bounds, int16_t x1, int16_t y1, int16_t x2, int16_t y2) {
  const int16_t offset_y = (bounds.size.h - RORSCHACH_BASE_HEIGHT) / 2;
  graphics_context_set_fill_color(ctx, GColorBlack);
  prv_draw_rect_seg(ctx, x1, y1, x2 - x1, y2 - y1, offset_y);
  prv_draw_rect_seg(ctx, bounds.size.w - x2, y1, x2 - x1, y2 - y1, offset_y);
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

// Longest distance between two open ends that get joined, in digits/ coordinates.
// 20 is the distance between two neighbouring strokes.
#define JOIN_DISTANCE 20
#define MAX_OPEN_ENDS 40
// Outermost column of the left half, in digits/ coordinates
#define OUTER_X 10

typedef struct {
  int16_t x, y;
  size_t digit;
  bool is_hour;
  bool is_vertical;  // end of a vertical stroke
  bool is_start;     // top end of a vertical stroke, or v1 end of a horizontal one
} OpenEnd;

// Hours are drawn in the right half: this gives the x of their reflection on the left,
// so that all the digits can be compared in the same half.
static int16_t prv_to_left_half(int16_t x, bool is_hour) {
  return is_hour ? RORSCHACH_BASE_WIDTH - x : x;
}

static bool prv_segment_contains(const RorschachSegment *s, bool is_hour, int16_t x, int16_t y) {
  const int16_t sx = prv_to_left_half(x, is_hour);
  if (s->is_rectangle) {
    return sx >= s->v1 && sx <= s->v1 + s->w && y >= s->v2 && y <= s->v2 + s->h;
  }
  if (s->is_vertical) {
    return sx == s->c && y >= s->v1 && y <= s->v2;
  }
  return y == s->c && sx >= s->v1 && sx <= s->v2;
}

// Draws the link between two points given in the left half, and its reflection
static void prv_draw_join(GContext *ctx, GRect bounds, int16_t xa, int16_t ya, bool a_is_hour,
                          int16_t xb, int16_t yb, bool b_is_hour) {
  if (s_bold_layout) {
    xa = rorschach_bold_x(xa);
    xb = rorschach_bold_x(xb);
    ya = rorschach_bold_y(ya, a_is_hour);
    yb = rorschach_bold_y(yb, b_is_hour);
  }
  rorschach_draw_box(ctx, bounds,
                     (xa < xb) ? xa : xb, (ya < yb) ? ya : yb,
                     (xa < xb) ? xb : xa, (ya < yb) ? yb : ya);
}

// In the outer column, a vertical open end also joins the horizontal stroke or the block it
// points at across the hours and the minutes, e.g. the left stroke of the 4 with the 8 in 08:40.
// The other columns are left alone: joining both strokes of the 4 would close it.
static void prv_join_outer_end(GContext *ctx, GRect bounds, const RorschachDigitData *const *digits,
                               const bool *is_hour, size_t count, const OpenEnd *end) {
  if (!end->is_vertical || end->x != OUTER_X) {
    return;
  }
  const int16_t target_y = end->y + (end->is_start ? -JOIN_DISTANCE : JOIN_DISTANCE);
  for (size_t d = 0; d < count; d++) {
    if (is_hour[d] == end->is_hour) {
      continue;
    }
    for (size_t i = 0; i < digits[d]->count; i++) {
      const RorschachSegment *s = &digits[d]->segments[i];
      if ((s->is_rectangle || !s->is_vertical) &&
          prv_segment_contains(s, is_hour[d], end->x, target_y)) {
        prv_draw_join(ctx, bounds, end->x, end->y, end->is_hour, end->x, target_y, is_hour[d]);
        return;
      }
    }
  }
}

void rorschach_join_open_ends(GContext *ctx, GRect bounds, const RorschachDigitData *const *digits,
                              const bool *is_hour, size_t count) {
  OpenEnd ends[MAX_OPEN_ENDS];
  size_t end_count = 0;

  // An end is open when no other stroke, of any digit, goes through it
  for (size_t d = 0; d < count; d++) {
    for (size_t i = 0; i < digits[d]->count; i++) {
      const RorschachSegment *s = &digits[d]->segments[i];
      if (s->is_rectangle) {
        continue;
      }
      for (int side = 0; side < 2; side++) {
        const int16_t v = (side == 0) ? s->v1 : s->v2;
        const int16_t x = prv_to_left_half(s->is_vertical ? s->c : v, is_hour[d]);
        const int16_t y = s->is_vertical ? v : s->c;

        bool is_open = true;
        for (size_t d2 = 0; d2 < count && is_open; d2++) {
          for (size_t i2 = 0; i2 < digits[d2]->count && is_open; i2++) {
            const RorschachSegment *other = &digits[d2]->segments[i2];
            is_open = (other == s) || !prv_segment_contains(other, is_hour[d2], x, y);
          }
        }
        if (is_open && end_count < MAX_OPEN_ENDS) {
          ends[end_count++] = (OpenEnd){ x, y, d, is_hour[d], s->is_vertical, side == 0 };
        }
      }
    }
  }

  for (size_t a = 0; a < end_count; a++) {
    prv_join_outer_end(ctx, bounds, digits, is_hour, count, &ends[a]);

    for (size_t b = a + 1; b < end_count; b++) {
      const int16_t dx = abs(ends[a].x - ends[b].x);
      const int16_t dy = abs(ends[a].y - ends[b].y);
      const bool is_aligned = (dx == 0 || dy == 0);
      if (ends[a].digit == ends[b].digit || !is_aligned || dx + dy > JOIN_DISTANCE) {
        continue;
      }
      // The hours and the minutes only join where a vertical stroke meets a horizontal one
      if (ends[a].is_hour != ends[b].is_hour && ends[a].is_vertical == ends[b].is_vertical) {
        continue;
      }
      // Two vertical strokes side by side stay apart, e.g. the two 4s in 08:44
      if (ends[a].is_vertical && ends[b].is_vertical) {
        continue;
      }

      prv_draw_join(ctx, bounds, ends[a].x, ends[a].y, ends[a].is_hour,
                    ends[b].x, ends[b].y, ends[b].is_hour);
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