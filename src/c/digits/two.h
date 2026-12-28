#pragma once
#include "../number_base.h"

static const Stroke TWO_HOUR_LEFT_STROKES[] = {
  {100, 20, 140, 20},
  {140, 20, 140, 50},
  {110, 50, 140, 50},
  {110, 50, 110, 90},
  {110, 90, 160, 90},
};

static const Stroke TWO_HOUR_RIGHT_STROKES[] = {
  {140, 30, 190, 30},
  {190, 30, 190, 60},
  {160, 60, 190, 60},
  {160, 60, 160, 90},
  {160, 90, 190, 90},
};

static const Stroke TWO_HOUR_RIGHT_LONG_STROKES[] = {
  {110, 30, 160, 30},
  {160, 30, 160, 60},
  {130, 60, 160, 60},
  {130, 60, 130, 90},
  {130, 90, 190, 90},
};

static const Stroke TWO_MINUTE_LEFT_STROKES[] = {
  {10, 110, 40, 110},
  {40, 110, 40, 140},
  {10, 140, 40, 140},
  {10, 140, 10, 170},
  {10, 170, 60, 170},
};

static const Stroke TWO_MINUTE_LEFT_BIS_STROKES[] = {
  {10, 110, 40, 110},
  {40, 110, 40, 140},
  {10, 140, 40, 140},
  {10, 140, 10, 170},
  {10, 170, 90, 170},
};

static const Stroke TWO_MINUTE_LEFT_LONG_STROKES[] = {
  {10, 110, 70, 110},
  {70, 110, 70, 140},
  {40, 140, 70, 140},
  {40, 140, 40, 170},
  {40, 170, 90, 170},
};

static const Stroke TWO_MINUTE_RIGHT_STROKES[] = {
  {40, 110, 90, 110},
  {90, 110, 90, 150},
  {60, 150, 90, 150},
  {60, 150, 60, 180},
  {60, 180, 100, 180},
};

static const Digit two_hour_left = { TWO_HOUR_LEFT_STROKES, ARRAY_LENGTH(TWO_HOUR_LEFT_STROKES) };
static const Digit two_hour_right = { TWO_HOUR_RIGHT_STROKES, ARRAY_LENGTH(TWO_HOUR_RIGHT_STROKES) };
static const Digit two_hour_right_long = { TWO_HOUR_RIGHT_LONG_STROKES, ARRAY_LENGTH(TWO_HOUR_RIGHT_LONG_STROKES) };
static const Digit two_minute_left = { TWO_MINUTE_LEFT_STROKES, ARRAY_LENGTH(TWO_MINUTE_LEFT_STROKES) };
static const Digit two_minute_left_bis = { TWO_MINUTE_LEFT_BIS_STROKES, ARRAY_LENGTH(TWO_MINUTE_LEFT_BIS_STROKES) };
static const Digit two_minute_left_long = { TWO_MINUTE_LEFT_LONG_STROKES, ARRAY_LENGTH(TWO_MINUTE_LEFT_LONG_STROKES) };
static const Digit two_minute_right = { TWO_MINUTE_RIGHT_STROKES, ARRAY_LENGTH(TWO_MINUTE_RIGHT_STROKES) };