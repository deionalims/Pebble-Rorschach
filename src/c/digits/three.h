#pragma once
#include "digit.h"

static const Stroke THREE_HOUR_ONES_STROKES[] = {
  {140, 30, 190, 30},
  {190, 30, 190, 90},
  {140, 90, 190, 90},
  {160, 60, 190, 60},
};

static const Stroke THREE_HOUR_ONES_AFTER_1_STROKES[] = {
  {110, 30, 160, 30},
  {160, 30, 160, 90},
  {110, 90, 160, 90},
  {130, 60, 190, 60},
};

static const Stroke THREE_MINUTE_TENS_STROKES[] = {
  {10, 110, 40, 110},
  {40, 110, 40, 170},
  {20, 140, 60, 140},
  {10, 170, 40, 170},
};

static const Stroke THREE_MINUTE_TENS_BEFORE_1_STROKES[] = {
  {10, 110, 70, 110},
  {70, 110, 70, 170},
  {40, 140, 80, 140},
  {10, 170, 70, 170},
};

static const Stroke THREE_MINUTE_ONES_STROKES[] = {
  {40, 110, 90, 110},
  {90, 110, 90, 180},
  {40, 180, 90, 180},
  {60, 150, 100, 150},
};

static const Digit three_hour_ones = { THREE_HOUR_ONES_STROKES, ARRAY_LENGTH(THREE_HOUR_ONES_STROKES) };
static const Digit three_hour_ones_after_1 = { THREE_HOUR_ONES_AFTER_1_STROKES, ARRAY_LENGTH(THREE_HOUR_ONES_AFTER_1_STROKES) };
static const Digit three_minute_tens = { THREE_MINUTE_TENS_STROKES, ARRAY_LENGTH(THREE_MINUTE_TENS_STROKES) };
static const Digit three_minute_tens_before_1 = { THREE_MINUTE_TENS_BEFORE_1_STROKES, ARRAY_LENGTH(THREE_MINUTE_TENS_BEFORE_1_STROKES) };
static const Digit three_minute_ones = { THREE_MINUTE_ONES_STROKES, ARRAY_LENGTH(THREE_MINUTE_ONES_STROKES) };
