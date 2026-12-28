#pragma once
#include "../number_base.h"

static const Stroke FIVE_HOUR_RIGHT_STROKES[] = {
  {160, 30, 190, 30},
  {160, 30, 160, 60},
  {160, 60, 190, 60},
  {190, 60, 190, 90},
  {140, 90, 190, 90},
};

static const Stroke FIVE_HOUR_RIGHT_LONG_STROKES[] = {
  {130, 30, 190, 30},
  {130, 30, 130, 60},
  {130, 60, 160, 60},
  {160, 60, 160, 90},
  {110, 90, 160, 90},
};

static const Stroke FIVE_MINUTE_LEFT_STROKES[] = {
  {10, 110, 60, 110},
  {10, 110, 10, 140},
  {10, 140, 40, 140},
  {40, 140, 40, 170},
  {10, 170, 40, 170},
};

static const Stroke FIVE_MINUTE_LEFT_LONG_STROKES[] = {
  {40, 110, 90, 110},
  {40, 110, 40, 140},
  {40, 140, 70, 140},
  {70, 140, 70, 170},
  {10, 170, 70, 170},
};

static const Stroke FIVE_MINUTE_RIGHT_STROKES[] = {
  {60, 110, 100, 110},
  {60, 110, 60, 150},
  {60, 150, 90, 150},
  {90, 150, 90, 180},
  {40, 180, 90, 180},
};

static const Digit five_hour_right = { FIVE_HOUR_RIGHT_STROKES, ARRAY_LENGTH(FIVE_HOUR_RIGHT_STROKES) };
static const Digit five_hour_right_long = { FIVE_HOUR_RIGHT_LONG_STROKES, ARRAY_LENGTH(FIVE_HOUR_RIGHT_LONG_STROKES) };
static const Digit five_minute_left = { FIVE_MINUTE_LEFT_STROKES, ARRAY_LENGTH(FIVE_MINUTE_LEFT_STROKES) };
static const Digit five_minute_left_long = { FIVE_MINUTE_LEFT_LONG_STROKES, ARRAY_LENGTH(FIVE_MINUTE_LEFT_LONG_STROKES) };
static const Digit five_minute_right = { FIVE_MINUTE_RIGHT_STROKES, ARRAY_LENGTH(FIVE_MINUTE_RIGHT_STROKES) };