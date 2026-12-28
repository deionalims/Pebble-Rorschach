#pragma once
#include "../number_base.h"

static const Stroke THREE_HOUR_RIGHT_STROKES[] = {
  {140, 30, 190, 30},
  {190, 30, 190, 90},
  {140, 90, 190, 90},
  {160, 60, 190, 60},
};

static const Stroke THREE_HOUR_RIGHT_LONG_STROKES[] = {
  {110, 30, 160, 30},
  {160, 30, 160, 90},
  {110, 90, 160, 90},
  {130, 60, 190, 60},
};

static const Stroke THREE_MINUTE_LEFT_STROKES[] = {
  {10, 110, 40, 110},
  {40, 110, 40, 170},
  {20, 140, 60, 140},
  {10, 170, 40, 170},
};

static const Stroke THREE_MINUTE_LEFT_LONG_STROKES[] = {
  {10, 110, 70, 110},
  {70, 110, 70, 170},
  {40, 140, 80, 140},
  {10, 170, 70, 170},
};

static const Stroke THREE_MINUTE_RIGHT_STROKES[] = {
  {40, 110, 90, 110},
  {90, 110, 90, 180},
  {40, 180, 90, 180},
  {60, 150, 100, 150},
};

static const Digit three_hour_right = { THREE_HOUR_RIGHT_STROKES, ARRAY_LENGTH(THREE_HOUR_RIGHT_STROKES) };
static const Digit three_hour_right_long = { THREE_HOUR_RIGHT_LONG_STROKES, ARRAY_LENGTH(THREE_HOUR_RIGHT_LONG_STROKES) };
static const Digit three_minute_left = { THREE_MINUTE_LEFT_STROKES, ARRAY_LENGTH(THREE_MINUTE_LEFT_STROKES) };
static const Digit three_minute_left_long = { THREE_MINUTE_LEFT_LONG_STROKES, ARRAY_LENGTH(THREE_MINUTE_LEFT_LONG_STROKES) };
static const Digit three_minute_right = { THREE_MINUTE_RIGHT_STROKES, ARRAY_LENGTH(THREE_MINUTE_RIGHT_STROKES) };