#pragma once
#include "../number_base.h"

static const Stroke ZERO_HOUR_LEFT_STROKES[] = {
  {110, 20, 110, 90},
  {140, 20, 140, 90},
  {110, 20, 140, 20},
  {110, 90, 140, 90},
};

static const Stroke ZERO_HOUR_RIGHT_STROKES[] = {
  {160, 30, 160, 90},
  {190, 30, 190, 90},
  {160, 30, 190, 30},
  {160, 90, 190, 90},
};

static const Stroke ZERO_HOUR_RIGHT_LONG_STROKES[] = {
  {130, 30, 130, 90},
  {160, 30, 160, 90},
  {130, 30, 160, 30},
  {130, 90, 160, 90},
};

static const Stroke ZERO_MINUTE_LEFT_STROKES[] = {
  {10, 110, 10, 170},
  {40, 110, 40, 170},
  {10, 110, 40, 110},
  {10, 170, 40, 170},
};

static const Stroke ZERO_MINUTE_LEFT_LONG_STROKES[] = {
  {40, 110, 40, 170},
  {70, 110, 70, 170},
  {40, 110, 70, 110},
  {40, 170, 70, 170},
};

static const Stroke ZERO_MINUTE_RIGHT_STROKES[] = {
  {60, 110, 60, 180},
  {90, 110, 90, 180},
  {60, 110, 90, 110},
  {60, 180, 90, 180},
};

static const Digit zero_hour_left = { ZERO_HOUR_LEFT_STROKES, ARRAY_LENGTH(ZERO_HOUR_LEFT_STROKES) };
static const Digit zero_hour_right = { ZERO_HOUR_RIGHT_STROKES, ARRAY_LENGTH(ZERO_HOUR_RIGHT_STROKES) };
static const Digit zero_hour_right_long = { ZERO_HOUR_RIGHT_LONG_STROKES, ARRAY_LENGTH(ZERO_HOUR_RIGHT_LONG_STROKES) };
static const Digit zero_minute_left = { ZERO_MINUTE_LEFT_STROKES, ARRAY_LENGTH(ZERO_MINUTE_LEFT_STROKES) };
static const Digit zero_minute_left_long = { ZERO_MINUTE_LEFT_LONG_STROKES, ARRAY_LENGTH(ZERO_MINUTE_LEFT_LONG_STROKES) };
static const Digit zero_minute_right = { ZERO_MINUTE_RIGHT_STROKES, ARRAY_LENGTH(ZERO_MINUTE_RIGHT_STROKES) };