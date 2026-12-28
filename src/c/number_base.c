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

static Stroke prv_to_bold_layout(Stroke s, bool is_hour) {
  return (Stroke){
    rorschach_bold_x(s.x1), rorschach_bold_y(s.y1, is_hour),
    rorschach_bold_x(s.x2), rorschach_bold_y(s.y2, is_hour)
  };
}

static void prv_draw_stroke(GContext *ctx, GRect bounds, Stroke s) {
  const int16_t half = s_stroke_width / 2;
  const int16_t offset_y = (bounds.size.h - RORSCHACH_BASE_HEIGHT) / 2;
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

void rorschach_draw_digit(GContext *ctx, GRect bounds, const Digit *digit, bool is_hour) {
  for (size_t i = 0; i < digit->count; i++) {
    const Stroke s = digit->strokes[i];
    draw_stroke_and_reflection(ctx, bounds, s_bold_layout ? prv_to_bold_layout(s, is_hour) : s);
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
  bool is_start;     // top end of a vertical stroke, or first end of a horizontal one
} OpenEnd;

// Hours are drawn in the right half: this gives the x of their reflection on the left,
// so that all the digits can be compared in the same half.
static int16_t prv_to_left_half(int16_t x, bool is_hour) {
  return is_hour ? RORSCHACH_BASE_WIDTH - x : x;
}

static bool prv_is_vertical(const Stroke *s) {
  return s->x1 == s->x2;
}

static bool prv_is_block(const Stroke *s) {
  return s->x1 != s->x2 && s->y1 != s->y2;
}

// Is this point of the left half on the stroke?
static bool prv_stroke_contains(const Stroke *s, bool is_hour, int16_t x, int16_t y) {
  const int16_t stroke_x = prv_to_left_half(x, is_hour);
  return stroke_x >= s->x1 && stroke_x <= s->x2 && y >= s->y1 && y <= s->y2;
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
  draw_stroke_and_reflection(ctx, bounds, (Stroke){
    (xa < xb) ? xa : xb, (ya < yb) ? ya : yb,
    (xa < xb) ? xb : xa, (ya < yb) ? yb : ya
  });
}

// In the outer column, a vertical open end also joins the horizontal stroke or the block it
// points at across the hours and the minutes, e.g. the left stroke of the 4 with the 8 in 08:40.
// The other columns are left alone: joining both strokes of the 4 would close it.
static void prv_join_outer_end(GContext *ctx, GRect bounds, const Digit *const *digits,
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
      const Stroke *s = &digits[d]->strokes[i];
      if (!prv_is_vertical(s) &&
          prv_stroke_contains(s, is_hour[d], end->x, target_y)) {
        prv_draw_join(ctx, bounds, end->x, end->y, end->is_hour, end->x, target_y, is_hour[d]);
        return;
      }
    }
  }
}

void rorschach_join_open_ends(GContext *ctx, GRect bounds, const Digit *const *digits,
                              const bool *is_hour, size_t count) {
  OpenEnd ends[MAX_OPEN_ENDS];
  size_t end_count = 0;

  // An end is open when no other stroke, of any digit, goes through it
  for (size_t d = 0; d < count; d++) {
    for (size_t i = 0; i < digits[d]->count; i++) {
      const Stroke *s = &digits[d]->strokes[i];
      if (prv_is_block(s)) {
        continue;
      }
      for (int side = 0; side < 2; side++) {
        const int16_t x = prv_to_left_half((side == 0) ? s->x1 : s->x2, is_hour[d]);
        const int16_t y = (side == 0) ? s->y1 : s->y2;

        bool is_open = true;
        for (size_t d2 = 0; d2 < count && is_open; d2++) {
          for (size_t i2 = 0; i2 < digits[d2]->count && is_open; i2++) {
            const Stroke *other = &digits[d2]->strokes[i2];
            is_open = (other == s) || !prv_stroke_contains(other, is_hour[d2], x, y);
          }
        }
        if (is_open && end_count < MAX_OPEN_ENDS) {
          ends[end_count++] = (OpenEnd){ x, y, d, is_hour[d], prv_is_vertical(s), side == 0 };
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