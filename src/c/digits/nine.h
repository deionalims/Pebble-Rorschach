#pragma once
#include "../number_base.h"

static const Stroke NINE_HOUR_RIGHT_STROKES[] = {
  {160, 30, 190, 60},
  {190, 30, 190, 90},
  {130, 90, 190, 90},
};

static const Stroke NINE_HOUR_RIGHT_LONG_STROKES[] = {
  {130, 30, 160, 60},
  {160, 30, 160, 90},
  {110, 90, 160, 90},
};

static const Stroke NINE_MINUTE_RIGHT_STROKES[] = {
  {40, 180, 90, 180},
  {90, 110, 90, 180},
  {60, 110, 90, 150},
};

static const Digit nine_hour_right = { NINE_HOUR_RIGHT_STROKES, ARRAY_LENGTH(NINE_HOUR_RIGHT_STROKES) };
static const Digit nine_hour_right_long = { NINE_HOUR_RIGHT_LONG_STROKES, ARRAY_LENGTH(NINE_HOUR_RIGHT_LONG_STROKES) };
static const Digit nine_minute_right = { NINE_MINUTE_RIGHT_STROKES, ARRAY_LENGTH(NINE_MINUTE_RIGHT_STROKES) };