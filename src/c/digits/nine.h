#pragma once
#include "digit.h"

static const Stroke NINE_HOUR_ONES_STROKES[] = {
  {160, 30, 190, 60},
  {190, 30, 190, 90},
  {130, 90, 190, 90},
};

static const Stroke NINE_HOUR_ONES_AFTER_1_STROKES[] = {
  {130, 30, 160, 60},
  {160, 30, 160, 90},
  {110, 90, 160, 90},
};

static const Stroke NINE_MINUTE_ONES_STROKES[] = {
  {40, 180, 90, 180},
  {90, 110, 90, 180},
  {60, 110, 90, 150},
};

static const Digit nine_hour_ones = { NINE_HOUR_ONES_STROKES, ARRAY_LENGTH(NINE_HOUR_ONES_STROKES) };
static const Digit nine_hour_ones_after_1 = { NINE_HOUR_ONES_AFTER_1_STROKES, ARRAY_LENGTH(NINE_HOUR_ONES_AFTER_1_STROKES) };
static const Digit nine_minute_ones = { NINE_MINUTE_ONES_STROKES, ARRAY_LENGTH(NINE_MINUTE_ONES_STROKES) };
