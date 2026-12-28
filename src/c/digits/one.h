#pragma once
#include "digit.h"

static const Stroke ONE_HOUR_TENS_STROKES[] = {
  {110, 10, 110, 110}
};

static const Stroke ONE_HOUR_ONES_STROKES[] = {
  {160, 30, 160, 110}
};

static const Stroke ONE_MINUTE_TENS_STROKES[] = {
  {40, 90, 40, 180}
};

static const Stroke ONE_MINUTE_ONES_STROKES[] = {
  {90, 90, 90, 190}
};

static const Digit one_hour_tens = {
  ONE_HOUR_TENS_STROKES, ARRAY_LENGTH(ONE_HOUR_TENS_STROKES)
};
static const Digit one_hour_ones = {
  ONE_HOUR_ONES_STROKES, ARRAY_LENGTH(ONE_HOUR_ONES_STROKES)
};
static const Digit one_minute_tens = {
  ONE_MINUTE_TENS_STROKES, ARRAY_LENGTH(ONE_MINUTE_TENS_STROKES)
};
static const Digit one_minute_ones = {
  ONE_MINUTE_ONES_STROKES, ARRAY_LENGTH(ONE_MINUTE_ONES_STROKES)
};
