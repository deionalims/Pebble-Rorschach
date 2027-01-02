#pragma once
#include "digit.h"

static const Stroke FOUR_HOUR_ONES_STROKES[] = {
  {160, 30, 160, 70},
  {160, 70, 190, 70},
  {190, 40, 190, 110},
};

static const Stroke FOUR_HOUR_ONES_AFTER_1_STROKES[] = {
  {130, 20, 130, 70},
  {130, 70, 160, 70},
  {160, 40, 160, 110},
};

static const Stroke FOUR_MINUTE_TENS_STROKES[] = {
  {10, 90, 10, 140},
  {10, 140, 60, 140},
  {40, 110, 40, 170},
};

static const Stroke FOUR_MINUTE_TENS_BEFORE_1_STROKES[] = {
  {40, 90, 40, 140},
  {40, 140, 70, 140},
  {70, 110, 70, 180},
};

static const Stroke FOUR_MINUTE_ONES_STROKES[] = {
  {60, 90, 60, 150},
  {60, 150, 100, 150},
  {90, 110, 90, 190},
};

// Shorter left line: see prv_get_minute_ones
static const Stroke FOUR_MINUTE_ONES_SHORT_STROKES[] = {
  {60, 110, 60, 150},
  {60, 150, 100, 150},
  {90, 110, 90, 190},
};

static const Digit four_hour_ones = { FOUR_HOUR_ONES_STROKES, ARRAY_LENGTH(FOUR_HOUR_ONES_STROKES) };
static const Digit four_hour_ones_after_1 = { FOUR_HOUR_ONES_AFTER_1_STROKES, ARRAY_LENGTH(FOUR_HOUR_ONES_AFTER_1_STROKES) };
static const Digit four_minute_tens = { FOUR_MINUTE_TENS_STROKES, ARRAY_LENGTH(FOUR_MINUTE_TENS_STROKES) };
static const Digit four_minute_tens_before_1 = { FOUR_MINUTE_TENS_BEFORE_1_STROKES, ARRAY_LENGTH(FOUR_MINUTE_TENS_BEFORE_1_STROKES) };
static const Digit four_minute_ones = { FOUR_MINUTE_ONES_STROKES, ARRAY_LENGTH(FOUR_MINUTE_ONES_STROKES) };
static const Digit four_minute_ones_short = { FOUR_MINUTE_ONES_SHORT_STROKES, ARRAY_LENGTH(FOUR_MINUTE_ONES_SHORT_STROKES) };
