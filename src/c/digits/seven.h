#pragma once
#include "../number_base.h"

static const Stroke SEVEN_HOUR_RIGHT_STROKES[] = {
  {140, 30, 180, 30},
  {180, 30, 180, 110},
  {160, 60, 190, 60},
};

static const Stroke SEVEN_HOUR_RIGHT_LONG_STROKES[] = {
  {110, 30, 160, 30},
  {160, 30, 160, 110},
  {130, 60, 190, 60},
};

static const Stroke SEVEN_MINUTE_RIGHT_STROKES[] = {
  {40, 110, 90, 110},
  {90, 110, 90, 190},
  {60, 150, 100, 150},
};

static const Digit seven_hour_right = { SEVEN_HOUR_RIGHT_STROKES, ARRAY_LENGTH(SEVEN_HOUR_RIGHT_STROKES) };
static const Digit seven_hour_right_long = { SEVEN_HOUR_RIGHT_LONG_STROKES, ARRAY_LENGTH(SEVEN_HOUR_RIGHT_LONG_STROKES) };
static const Digit seven_minute_right = { SEVEN_MINUTE_RIGHT_STROKES, ARRAY_LENGTH(SEVEN_MINUTE_RIGHT_STROKES) };