#pragma once
#include "digit.h"

static const Stroke SEVEN_HOUR_ONES_STROKES[] = {
  {140, 30, 180, 30},
  {180, 30, 180, 110},
  {160, 60, 190, 60},
};

static const Stroke SEVEN_HOUR_ONES_AFTER_1_STROKES[] = {
  {110, 30, 160, 30},
  {160, 30, 160, 110},
  {130, 60, 190, 60},
};

static const Stroke SEVEN_MINUTE_ONES_STROKES[] = {
  {40, 110, 90, 110},
  {90, 110, 90, 190},
  {60, 150, 100, 150},
};

static const Digit seven_hour_ones = { SEVEN_HOUR_ONES_STROKES, ARRAY_LENGTH(SEVEN_HOUR_ONES_STROKES) };
static const Digit seven_hour_ones_after_1 = { SEVEN_HOUR_ONES_AFTER_1_STROKES, ARRAY_LENGTH(SEVEN_HOUR_ONES_AFTER_1_STROKES) };
static const Digit seven_minute_ones = { SEVEN_MINUTE_ONES_STROKES, ARRAY_LENGTH(SEVEN_MINUTE_ONES_STROKES) };
