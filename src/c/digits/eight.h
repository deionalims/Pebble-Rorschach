#pragma once
#include "../number_base.h"

static const Stroke EIGHT_HOUR_RIGHT_STROKES[] = {
  {160, 30, 190, 90},
};

static const Stroke EIGHT_HOUR_RIGHT_LONG_STROKES[] = {
  {130, 30, 160, 90},
};

static const Stroke EIGHT_MINUTE_RIGHT_STROKES[] = {
  {60, 110, 90, 180},
};

static const Digit eight_hour_right = { EIGHT_HOUR_RIGHT_STROKES, ARRAY_LENGTH(EIGHT_HOUR_RIGHT_STROKES) };
static const Digit eight_hour_right_long = { EIGHT_HOUR_RIGHT_LONG_STROKES, ARRAY_LENGTH(EIGHT_HOUR_RIGHT_LONG_STROKES) };
static const Digit eight_minute_right = { EIGHT_MINUTE_RIGHT_STROKES, ARRAY_LENGTH(EIGHT_MINUTE_RIGHT_STROKES) };