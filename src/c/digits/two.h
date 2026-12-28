#pragma once
#include "digit.h"

static const Stroke TWO_HOUR_TENS_STROKES[] = {
  {100, 20, 140, 20},
  {140, 20, 140, 50},
  {110, 50, 140, 50},
  {110, 50, 110, 90},
  {110, 90, 160, 90},
};

static const Stroke TWO_HOUR_ONES_STROKES[] = {
  {140, 30, 190, 30},
  {190, 30, 190, 60},
  {160, 60, 190, 60},
  {160, 60, 160, 90},
  {160, 90, 190, 90},
};

static const Stroke TWO_HOUR_ONES_AFTER_1_STROKES[] = {
  {110, 30, 160, 30},
  {160, 30, 160, 60},
  {130, 60, 160, 60},
  {130, 60, 130, 90},
  {130, 90, 190, 90},
};

static const Stroke TWO_MINUTE_TENS_STROKES[] = {
  {10, 110, 40, 110},
  {40, 110, 40, 140},
  {10, 140, 40, 140},
  {10, 140, 10, 170},
  {10, 170, 60, 170},
};

static const Stroke TWO_MINUTE_TENS_BEFORE_4_OR_7_STROKES[] = {
  {10, 110, 40, 110},
  {40, 110, 40, 140},
  {10, 140, 40, 140},
  {10, 140, 10, 170},
  {10, 170, 90, 170},
};

static const Stroke TWO_MINUTE_TENS_BEFORE_1_STROKES[] = {
  {10, 110, 70, 110},
  {70, 110, 70, 140},
  {40, 140, 70, 140},
  {40, 140, 40, 170},
  {40, 170, 90, 170},
};

static const Stroke TWO_MINUTE_ONES_STROKES[] = {
  {40, 110, 90, 110},
  {90, 110, 90, 150},
  {60, 150, 90, 150},
  {60, 150, 60, 180},
  {60, 180, 100, 180},
};

static const Digit two_hour_tens = { TWO_HOUR_TENS_STROKES, ARRAY_LENGTH(TWO_HOUR_TENS_STROKES) };
static const Digit two_hour_ones = { TWO_HOUR_ONES_STROKES, ARRAY_LENGTH(TWO_HOUR_ONES_STROKES) };
static const Digit two_hour_ones_after_1 = { TWO_HOUR_ONES_AFTER_1_STROKES, ARRAY_LENGTH(TWO_HOUR_ONES_AFTER_1_STROKES) };
static const Digit two_minute_tens = { TWO_MINUTE_TENS_STROKES, ARRAY_LENGTH(TWO_MINUTE_TENS_STROKES) };
static const Digit two_minute_tens_before_4_or_7 = { TWO_MINUTE_TENS_BEFORE_4_OR_7_STROKES, ARRAY_LENGTH(TWO_MINUTE_TENS_BEFORE_4_OR_7_STROKES) };
static const Digit two_minute_tens_before_1 = { TWO_MINUTE_TENS_BEFORE_1_STROKES, ARRAY_LENGTH(TWO_MINUTE_TENS_BEFORE_1_STROKES) };
static const Digit two_minute_ones = { TWO_MINUTE_ONES_STROKES, ARRAY_LENGTH(TWO_MINUTE_ONES_STROKES) };
