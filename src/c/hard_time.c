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

static const Digit *const HOUR_TENS[] = {
  &zero_hour_tens, &one_hour_tens, &two_hour_tens,
};

static const Digit *const HOUR_ONES[] = {
  &zero_hour_ones, &one_hour_ones, &two_hour_ones,
  &three_hour_ones, &four_hour_ones, &five_hour_ones,
  &six_hour_ones, &seven_hour_ones, &eight_hour_ones,
  &nine_hour_ones,
};

// The 1 is narrow: the digit next to it moves closer or gets wider
static const Digit *const HOUR_ONES_AFTER_1[] = {
  &zero_hour_ones_after_1, &one_hour_ones, &two_hour_ones_after_1,
  &three_hour_ones_after_1, &four_hour_ones_after_1, &five_hour_ones_after_1,
  &six_hour_ones_after_1, &seven_hour_ones_after_1, &eight_hour_ones_after_1,
  &nine_hour_ones_after_1,
};

static const Digit *const MINUTE_TENS[] = {
  &zero_minute_tens, &one_minute_tens, &two_minute_tens,
  &three_minute_tens, &four_minute_tens, &five_minute_tens,
};

static const Digit *const MINUTE_TENS_BEFORE_1[] = {
  &zero_minute_tens_before_1, &one_minute_tens, &two_minute_tens_before_1,
  &three_minute_tens_before_1, &four_minute_tens_before_1, &five_minute_tens_before_1,
};

static const Digit *const MINUTE_ONES[] = {
  &zero_minute_ones, &one_minute_ones, &two_minute_ones,
  &three_minute_ones, &four_minute_ones, &five_minute_ones,
  &six_minute_ones, &seven_minute_ones, &eight_minute_ones,
  &nine_minute_ones,
};

static const Digit *prv_get_hour_ones(int tens, int ones) {
  return (tens == 1) ? HOUR_ONES_AFTER_1[ones] : HOUR_ONES[ones];
}

static const Digit *prv_get_minute_tens(int tens, int ones) {
  if (tens == 2 && (ones == 4 || ones == 7)) {
    return &two_minute_tens_before_4_or_7;
  }
  return (ones == 1) ? MINUTE_TENS_BEFORE_1[tens] : MINUTE_TENS[tens];
}

static const Digit *prv_get_minute_ones(int hour, int ones) {
  // The bottom line of the 3, 5 and 9 after a 1 would close the top of the 4, which would look like a 9
  const bool closes_four = hour == 13 || hour == 15 || hour == 19;
  if (ones == 4 && closes_four) {
    return &four_minute_ones_short;
  }
  return MINUTE_ONES[ones];
}

void draw_hard_time(GContext *ctx, GRect bounds, int hour, int minute) {
  const PlacedDigit digits[] = {
    {HOUR_TENS[hour / 10], .is_hour = true},
    {prv_get_hour_ones(hour / 10, hour % 10), .is_hour = true},
    {prv_get_minute_tens(minute / 10, minute % 10), .is_hour = false},
    {prv_get_minute_ones(hour, minute % 10), .is_hour = false},
  };

  for (size_t i = 0; i < ARRAY_LENGTH(digits); i++) {
    prv_draw_digit(ctx, bounds, digits[i].digit, digits[i].is_hour);
  }
  join_digits(ctx, bounds, digits, ARRAY_LENGTH(digits));
}
