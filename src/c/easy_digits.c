#include "easy_digits.h"
#include "number_base.h"

enum { L, R };     // columns: left, right
enum { T, M, B };  // rows: top, middle, bottom

// Columns of each digit, from the left edge of the half screen the number is read in
static const int16_t TENS_X[] = { [L] = 12, [R] = 38 };
static const int16_t ONES_X[] = { [L] = 62, [R] = 88 };

static const int16_t HOUR_Y[] = { [T] = 22, [M] = 54, [B] = 86 };
static const int16_t MINUTE_Y[] = { [T] = 110, [M] = 142, [B] = 174 };

// A straight line from one grid point to another
typedef struct {
  uint8_t col1, row1, col2, row2;
} EasyStroke;

typedef struct {
  uint8_t count;
  EasyStroke strokes[5];
} EasyDigit;

static const EasyDigit EASY_DIGITS[10] = {
  [0] = {4, {{L, T, R, T}, {L, B, R, B}, {L, T, L, B}, {R, T, R, B}}},
  [1] = {0, {{0}}},  // a single bar in the middle: see prv_draw_digit
  [2] = {5, {{L, T, R, T}, {R, T, R, M}, {L, M, R, M}, {L, M, L, B}, {L, B, R, B}}},
  [3] = {4, {{L, T, R, T}, {L, M, R, M}, {L, B, R, B}, {R, T, R, B}}},
  [4] = {3, {{L, T, L, M}, {L, M, R, M}, {R, T, R, B}}},
  [5] = {5, {{L, T, R, T}, {L, T, L, M}, {L, M, R, M}, {R, M, R, B}, {L, B, R, B}}},
  [6] = {5, {{L, T, R, T}, {L, T, L, B}, {L, M, R, M}, {R, M, R, B}, {L, B, R, B}}},
  [7] = {2, {{L, T, R, T}, {R, T, R, B}}},
  [8] = {5, {{L, T, R, T}, {L, M, R, M}, {L, B, R, B}, {L, T, L, B}, {R, T, R, B}}},
  [9] = {5, {{L, T, R, T}, {L, T, L, M}, {L, M, R, M}, {R, T, R, B}, {L, B, R, B}}},
};

static void prv_draw_digit(GContext *ctx, GRect bounds, int digit, int16_t origin_x,
                           const int16_t *cols, const int16_t *rows) {
  if (digit == 1) {
    const int16_t x = origin_x + (cols[L] + cols[R]) / 2;
    draw_stroke_and_reflection(ctx, bounds, (Stroke){x, rows[T], x, rows[B]});
    return;
  }

  const EasyDigit *d = &EASY_DIGITS[digit];
  for (int i = 0; i < d->count; i++) {
    const EasyStroke s = d->strokes[i];
    draw_stroke_and_reflection(ctx, bounds, (Stroke){
      origin_x + cols[s.col1], rows[s.row1],
      origin_x + cols[s.col2], rows[s.row2]
    });
  }
}

void rorschach_draw_easy_time(GContext *ctx, GRect bounds, int hour, int minute) {
  // Hours are read in the right half, minutes in the left half
  const int16_t half = bounds.size.w / 2;
  prv_draw_digit(ctx, bounds, hour / 10, half, TENS_X, HOUR_Y);
  prv_draw_digit(ctx, bounds, hour % 10, half, ONES_X, HOUR_Y);
  prv_draw_digit(ctx, bounds, minute / 10, 0, TENS_X, MINUTE_Y);
  prv_draw_digit(ctx, bounds, minute % 10, 0, ONES_X, MINUTE_Y);
}
