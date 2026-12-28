#pragma once
#include "digit.h"

static const Stroke SIX_HOUR_ONES_STROKES[] = {
  {160, 30, 190, 30},
  {160, 30, 160, 90},
  {160, 60, 190, 90},
};

static const Stroke SIX_HOUR_ONES_AFTER_1_STROKES[] = {
  {130, 30, 190, 30},
  {130, 30, 130, 90},
  {130, 60, 160, 90},
};

static const Stroke SIX_MINUTE_ONES_STROKES[] = {
  {60, 110, 100, 110},
  {60, 110, 60, 180},
  {60, 150, 90, 180},
};

static const Digit six_hour_ones = { SIX_HOUR_ONES_STROKES, ARRAY_LENGTH(SIX_HOUR_ONES_STROKES) };
static const Digit six_hour_ones_after_1 = { SIX_HOUR_ONES_AFTER_1_STROKES, ARRAY_LENGTH(SIX_HOUR_ONES_AFTER_1_STROKES) };
static const Digit six_minute_ones = { SIX_MINUTE_ONES_STROKES, ARRAY_LENGTH(SIX_MINUTE_ONES_STROKES) };
