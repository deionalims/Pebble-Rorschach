#include "hard_time.h"
#include "bold_layout.h"
#include "join_strokes.h"
#include "digits/zero.h"
#include "digits/one.h"
#include "digits/two.h"
#include "digits/three.h"
#include "digits/four.h"
#include "digits/five.h"
#include "digits/six.h"
#include "digits/seven.h"
#include "digits/eight.h"
#include "digits/nine.h"

static void prv_draw_digit(GContext *ctx, GRect bounds, const Digit *digit, bool is_hour) {
  for (size_t i = 0; i < digit->count; i++) {
    const Stroke s = digit->strokes[i];
    const GPoint top_left = apply_layout(GPoint(s.x1, s.y1), is_hour);
    const GPoint bottom_right = apply_layout(GPoint(s.x2, s.y2), is_hour);
    draw_stroke_and_reflection(ctx, bounds, (Stroke){
      top_left.x, top_left.y, bottom_right.x, bottom_right.y
    });
  }
}

void draw_hard_time(GContext *ctx, GRect bounds, int hour, int minute) {
  const int hour_left = hour / 10;
  const int hour_right = hour % 10;
  const int minute_left = minute / 10;
  const int minute_right = minute % 10;

  static const Digit *const HOURS_LEFT[3] = {
    &zero_hour_left, &one_hour_left, &two_hour_left
  };

  static const Digit *const HOURS_RIGHT[10] = {
    &zero_hour_right, &one_hour_right, &two_hour_right, &three_hour_right, &four_hour_right,
    &five_hour_right, &six_hour_right, &seven_hour_right, &eight_hour_right, &nine_hour_right
  };
  static const Digit *const HOURS_RIGHT_LONG[10] = {
    &zero_hour_right_long, &one_hour_right, &two_hour_right_long, &three_hour_right_long, &four_hour_right_long,
    &five_hour_right_long, &six_hour_right_long, &seven_hour_right_long, &eight_hour_right_long, &nine_hour_right_long
  };

  static const Digit *const MINUTES_LEFT[6] = {
    &zero_minute_left, &one_minute_left, &two_minute_left,
    &three_minute_left, &four_minute_left, &five_minute_left
  };
  static const Digit *const MINUTES_LEFT_LONG[6] = {
    &zero_minute_left_long, &one_minute_left, &two_minute_left_long,
    &three_minute_left_long, &four_minute_left_long, &five_minute_left_long
  };

  static const Digit *const MINUTES_RIGHT[10] = {
    &zero_minute_right, &one_minute_right, &two_minute_right, &three_minute_right, &four_minute_right,
    &five_minute_right, &six_minute_right, &seven_minute_right, &eight_minute_right, &nine_minute_right
  };

  const Digit *minutes_left;
  if (minute_left == 2 && (minute_right == 4 || minute_right == 7)) {
    minutes_left = &two_minute_left_bis;
  } else {
    minutes_left = (minute_right == 1) ? MINUTES_LEFT_LONG[minute_left] : MINUTES_LEFT[minute_left];
  }

  const Digit *hours_right = (hour_left == 1) ? HOURS_RIGHT_LONG[hour_right] : HOURS_RIGHT[hour_right];

  const PlacedDigit digits[] = {
    {HOURS_LEFT[hour_left], .is_hour = true},
    {hours_right, .is_hour = true},
    {minutes_left, .is_hour = false},
    {MINUTES_RIGHT[minute_right], .is_hour = false},
  };
  for (size_t i = 0; i < ARRAY_LENGTH(digits); i++) {
    prv_draw_digit(ctx, bounds, digits[i].digit, digits[i].is_hour);
  }
  join_digits(ctx, bounds, digits, ARRAY_LENGTH(digits));
}
