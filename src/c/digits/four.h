#pragma once
#include "../number_base.h"

static const Stroke FOUR_HOUR_RIGHT_STROKES[] = {
  {160, 30, 160, 70},
  {160, 70, 190, 70},
  {190, 40, 190, 110},
};

static const Stroke FOUR_HOUR_RIGHT_LONG_STROKES[] = {
  {130, 20, 130, 70},
  {130, 70, 160, 70},
  {160, 40, 160, 110},
};

static const Stroke FOUR_MINUTE_LEFT_STROKES[] = {
  {10, 110, 10, 140},
  {10, 140, 60, 140},
  {40, 110, 40, 170},
};

static const Stroke FOUR_MINUTE_LEFT_LONG_STROKES[] = {
  {40, 90, 40, 140},
  {40, 140, 70, 140},
  {70, 110, 70, 180},
};

static const Stroke FOUR_MINUTE_RIGHT_STROKES[] = {
  {60, 110, 60, 150},
  {60, 150, 100, 150},
  {90, 110, 90, 190},
};

static const Digit four_hour_right = { FOUR_HOUR_RIGHT_STROKES, ARRAY_LENGTH(FOUR_HOUR_RIGHT_STROKES) };
static const Digit four_hour_right_long = { FOUR_HOUR_RIGHT_LONG_STROKES, ARRAY_LENGTH(FOUR_HOUR_RIGHT_LONG_STROKES) };
static const Digit four_minute_left = { FOUR_MINUTE_LEFT_STROKES, ARRAY_LENGTH(FOUR_MINUTE_LEFT_STROKES) };
static const Digit four_minute_left_long = { FOUR_MINUTE_LEFT_LONG_STROKES, ARRAY_LENGTH(FOUR_MINUTE_LEFT_LONG_STROKES) };
static const Digit four_minute_right = { FOUR_MINUTE_RIGHT_STROKES, ARRAY_LENGTH(FOUR_MINUTE_RIGHT_STROKES) };