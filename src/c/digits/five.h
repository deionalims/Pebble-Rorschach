#pragma once
#include "digit.h"

static const Stroke FIVE_HOUR_ONES_STROKES[] = {
  {160, 30, 190, 30},
  {160, 30, 160, 60},
  {160, 60, 190, 60},
  {190, 60, 190, 90},
  {140, 90, 190, 90},
};

static const Stroke FIVE_HOUR_ONES_AFTER_1_STROKES[] = {
  {130, 30, 190, 30},
  {130, 30, 130, 60},
  {130, 60, 160, 60},
  {160, 60, 160, 90},
  {110, 90, 160, 90},
};

static const Stroke FIVE_MINUTE_TENS_STROKES[] = {
  {10, 110, 60, 110},
  {10, 110, 10, 140},
  {10, 140, 40, 140},
  {40, 140, 40, 170},
  {10, 170, 40, 170},
};

static const Stroke FIVE_MINUTE_TENS_BEFORE_1_STROKES[] = {
  {40, 110, 90, 110},
  {40, 110, 40, 140},
  {40, 140, 70, 140},
  {70, 140, 70, 170},
  {10, 170, 70, 170},
};

static const Stroke FIVE_MINUTE_ONES_STROKES[] = {
  {60, 110, 100, 110},
  {60, 110, 60, 150},
  {60, 150, 90, 150},
  {90, 150, 90, 180},
  {40, 180, 90, 180},
};

static const Digit five_hour_ones = { FIVE_HOUR_ONES_STROKES, ARRAY_LENGTH(FIVE_HOUR_ONES_STROKES) };
static const Digit five_hour_ones_after_1 = { FIVE_HOUR_ONES_AFTER_1_STROKES, ARRAY_LENGTH(FIVE_HOUR_ONES_AFTER_1_STROKES) };
static const Digit five_minute_tens = { FIVE_MINUTE_TENS_STROKES, ARRAY_LENGTH(FIVE_MINUTE_TENS_STROKES) };
static const Digit five_minute_tens_before_1 = { FIVE_MINUTE_TENS_BEFORE_1_STROKES, ARRAY_LENGTH(FIVE_MINUTE_TENS_BEFORE_1_STROKES) };
static const Digit five_minute_ones = { FIVE_MINUTE_ONES_STROKES, ARRAY_LENGTH(FIVE_MINUTE_ONES_STROKES) };
