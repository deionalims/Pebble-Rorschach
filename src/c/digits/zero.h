#pragma once
#include "digit.h"

static const Stroke ZERO_HOUR_TENS_STROKES[] = {
  {110, 20, 110, 90},
  {140, 20, 140, 90},
  {110, 20, 140, 20},
  {110, 90, 140, 90},
};

static const Stroke ZERO_HOUR_ONES_STROKES[] = {
  {160, 30, 160, 90},
  {190, 30, 190, 90},
  {160, 30, 190, 30},
  {160, 90, 190, 90},
};

static const Stroke ZERO_HOUR_ONES_AFTER_1_STROKES[] = {
  {130, 30, 130, 90},
  {160, 30, 160, 90},
  {130, 30, 160, 30},
  {130, 90, 160, 90},
};

static const Stroke ZERO_MINUTE_TENS_STROKES[] = {
  {10, 110, 10, 170},
  {40, 110, 40, 170},
  {10, 110, 40, 110},
  {10, 170, 40, 170},
};

static const Stroke ZERO_MINUTE_TENS_BEFORE_1_STROKES[] = {
  {40, 110, 40, 170},
  {70, 110, 70, 170},
  {40, 110, 70, 110},
  {40, 170, 70, 170},
};

static const Stroke ZERO_MINUTE_ONES_STROKES[] = {
  {60, 110, 60, 180},
  {90, 110, 90, 180},
  {60, 110, 90, 110},
  {60, 180, 90, 180},
};

static const Digit zero_hour_tens = { ZERO_HOUR_TENS_STROKES, ARRAY_LENGTH(ZERO_HOUR_TENS_STROKES) };
static const Digit zero_hour_ones = { ZERO_HOUR_ONES_STROKES, ARRAY_LENGTH(ZERO_HOUR_ONES_STROKES) };
static const Digit zero_hour_ones_after_1 = { ZERO_HOUR_ONES_AFTER_1_STROKES, ARRAY_LENGTH(ZERO_HOUR_ONES_AFTER_1_STROKES) };
static const Digit zero_minute_tens = { ZERO_MINUTE_TENS_STROKES, ARRAY_LENGTH(ZERO_MINUTE_TENS_STROKES) };
static const Digit zero_minute_tens_before_1 = { ZERO_MINUTE_TENS_BEFORE_1_STROKES, ARRAY_LENGTH(ZERO_MINUTE_TENS_BEFORE_1_STROKES) };
static const Digit zero_minute_ones = { ZERO_MINUTE_ONES_STROKES, ARRAY_LENGTH(ZERO_MINUTE_ONES_STROKES) };
