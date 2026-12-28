#pragma once
#include "digit.h"

static const Stroke EIGHT_HOUR_ONES_STROKES[] = {
  {160, 30, 190, 90},
};

static const Stroke EIGHT_HOUR_ONES_AFTER_1_STROKES[] = {
  {130, 30, 160, 90},
};

static const Stroke EIGHT_MINUTE_ONES_STROKES[] = {
  {60, 110, 90, 180},
};

static const Digit eight_hour_ones = { EIGHT_HOUR_ONES_STROKES, ARRAY_LENGTH(EIGHT_HOUR_ONES_STROKES) };
static const Digit eight_hour_ones_after_1 = { EIGHT_HOUR_ONES_AFTER_1_STROKES, ARRAY_LENGTH(EIGHT_HOUR_ONES_AFTER_1_STROKES) };
static const Digit eight_minute_ones = { EIGHT_MINUTE_ONES_STROKES, ARRAY_LENGTH(EIGHT_MINUTE_ONES_STROKES) };
