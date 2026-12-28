#pragma once
#include "../number_base.h"

static const Stroke SIX_HOUR_RIGHT_STROKES[] = {
  {160, 30, 190, 30},
  {160, 30, 160, 90},
  {160, 60, 190, 90},
};

static const Stroke SIX_HOUR_RIGHT_LONG_STROKES[] = {
  {130, 30, 190, 30},
  {130, 30, 130, 90},
  {130, 60, 160, 90},
};

static const Stroke SIX_MINUTE_RIGHT_STROKES[] = {
  {60, 110, 100, 110},
  {60, 110, 60, 180},
  {60, 150, 90, 180},
};

static const Digit six_hour_right = { SIX_HOUR_RIGHT_STROKES, ARRAY_LENGTH(SIX_HOUR_RIGHT_STROKES) };
static const Digit six_hour_right_long = { SIX_HOUR_RIGHT_LONG_STROKES, ARRAY_LENGTH(SIX_HOUR_RIGHT_LONG_STROKES) };
static const Digit six_minute_right = { SIX_MINUTE_RIGHT_STROKES, ARRAY_LENGTH(SIX_MINUTE_RIGHT_STROKES) };