#include "join_strokes.h"
#include "bold_layout.h"

// How the digits join:
//  1. Two open ends of different digits join when they are close, e.g. 22:49.
//     Vertical strokes that are side by side stay apart, e.g. the two 4s in 08:44.
//     Horizontal strokes that are one above the other, a full JOIN_DISTANCE apart, stay apart too,
//     e.g. the bottom of the 2 and the middle of the 3 in 10:23.
//     The hours and the minutes only join where a vertical stroke meets a horizontal one,
//     so 02:20 stays apart.
//  2. In the outer column, a vertical open end also joins the hour or minute stroke it points at,
//     even if that stroke has no open end there, e.g. the 4 and the 8 in 08:40.
//
// All the coordinates below are those of the files in digits/. The picture is symmetrical,
// so the hours are compared with the minutes in the left half, where the minutes are drawn.

#define JOIN_DISTANCE 20  // distance between two neighbouring strokes
#define OUTER_X 10        // outer column of the left half
#define MAX_OPEN_ENDS 40  // 4 digits x 5 strokes x 2 ends

// The end of a stroke that touches no other stroke
typedef struct {
  GPoint point;
  const PlacedDigit *digit;
  bool is_vertical;  // belongs to a vertical stroke
  bool is_top;       // top end of a vertical stroke
} OpenEnd;

// ---- Strokes ----

static bool prv_is_vertical(const Stroke *stroke) {
  return stroke->x1 == stroke->x2;
}

static bool prv_is_block(const Stroke *stroke) {
  return stroke->x1 != stroke->x2 && stroke->y1 != stroke->y2;
}

static Stroke prv_to_left_half(Stroke s, bool is_hour) {
  return is_hour ? (Stroke){DRAWING_WIDTH - s.x2, s.y1, DRAWING_WIDTH - s.x1, s.y2} : s;
}

static bool prv_contains(const Stroke *stroke, GPoint point) {
  return point.x >= stroke->x1 && point.x <= stroke->x2 &&
         point.y >= stroke->y1 && point.y <= stroke->y2;
}

// ---- Finding the open ends ----

static bool prv_is_open(GPoint point, const Stroke *own_stroke,
                        const PlacedDigit *digits, size_t digit_count) {
  for (size_t d = 0; d < digit_count; d++) {
    const Digit *digit = digits[d].digit;
    for (size_t i = 0; i < digit->count; i++) {
      const Stroke other = prv_to_left_half(digit->strokes[i], digits[d].is_hour);
      if (&digit->strokes[i] != own_stroke && prv_contains(&other, point)) {
        return false;
      }
    }
  }
  return true;
}

static size_t prv_find_open_ends(OpenEnd *ends, const PlacedDigit *digits, size_t digit_count) {
  size_t end_count = 0;
  for (size_t d = 0; d < digit_count; d++) {
    const Digit *digit = digits[d].digit;
    for (size_t i = 0; i < digit->count; i++) {
      const Stroke stroke = prv_to_left_half(digit->strokes[i], digits[d].is_hour);
      if (prv_is_block(&stroke)) {
        continue;
      }
      const GPoint points[] = { GPoint(stroke.x1, stroke.y1), GPoint(stroke.x2, stroke.y2) };
      for (size_t p = 0; p < ARRAY_LENGTH(points); p++) {
        if (end_count < MAX_OPEN_ENDS &&
            prv_is_open(points[p], &digit->strokes[i], digits, digit_count)) {
          const bool is_vertical = prv_is_vertical(&stroke);
          ends[end_count++] = (OpenEnd){
            .point = points[p],
            .digit = &digits[d],
            .is_vertical = is_vertical,
            .is_top = is_vertical && p == 0,
          };
        }
      }
    }
  }
  return end_count;
}

// ---- Joining ----

static void prv_draw_join(GContext *ctx, GRect bounds, GPoint a, bool a_is_hour,
                          GPoint b, bool b_is_hour) {
  a = apply_layout(a, a_is_hour);
  b = apply_layout(b, b_is_hour);
  draw_stroke_and_reflection(ctx, bounds, (Stroke){
    (a.x < b.x) ? a.x : b.x, (a.y < b.y) ? a.y : b.y,
    (a.x < b.x) ? b.x : a.x, (a.y < b.y) ? b.y : a.y
  });
}

static bool prv_are_close(const OpenEnd *a, const OpenEnd *b) {
  const int16_t dx = abs(a->point.x - b->point.x);
  const int16_t dy = abs(a->point.y - b->point.y);
  return (dx == 0 && dy <= JOIN_DISTANCE) || (dy == 0 && dx <= JOIN_DISTANCE);
}

// Rule 1
static bool prv_can_join(const OpenEnd *a, const OpenEnd *b) {
  if (a->digit == b->digit || !prv_are_close(a, b)) {
    return false;
  }
  const bool is_hour_with_minute = a->digit->is_hour != b->digit->is_hour;
  if (is_hour_with_minute) {
    return a->is_vertical != b->is_vertical;
  }
  const bool are_side_by_side = a->is_vertical && b->is_vertical;
  const bool are_stacked = !a->is_vertical && !b->is_vertical &&
                           abs(a->point.y - b->point.y) >= JOIN_DISTANCE;
  return !are_side_by_side && !are_stacked;
}

// Rule 2
static void prv_join_outer_end(GContext *ctx, GRect bounds, const OpenEnd *end,
                               const PlacedDigit *digits, size_t digit_count) {
  if (!end->is_vertical || end->point.x != OUTER_X) {
    return;
  }
  const bool is_hour = end->digit->is_hour;
  const GPoint target = GPoint(
    end->point.x,
    end->point.y + (end->is_top ? -JOIN_DISTANCE : JOIN_DISTANCE)
  );
  for (size_t d = 0; d < digit_count; d++) {
    if (digits[d].is_hour == is_hour) {
      continue;
    }
    const Digit *digit = digits[d].digit;
    for (size_t i = 0; i < digit->count; i++) {
      const Stroke stroke = prv_to_left_half(digit->strokes[i], digits[d].is_hour);
      if (!prv_is_vertical(&stroke) && prv_contains(&stroke, target)) {
        prv_draw_join(ctx, bounds, end->point, is_hour, target, !is_hour);
        return;
      }
    }
  }
}

void join_digits(GContext *ctx, GRect bounds, const PlacedDigit *digits, size_t digit_count) {
  OpenEnd ends[MAX_OPEN_ENDS];
  const size_t end_count = prv_find_open_ends(ends, digits, digit_count);

  for (size_t i = 0; i < end_count; i++) {
    const OpenEnd *a = &ends[i];
    prv_join_outer_end(ctx, bounds, a, digits, digit_count);

    for (size_t j = i + 1; j < end_count; j++) {
      const OpenEnd *b = &ends[j];
      if (prv_can_join(a, b)) {
        prv_draw_join(ctx, bounds, a->point, a->digit->is_hour, b->point, b->digit->is_hour);
      }
    }
  }
}
