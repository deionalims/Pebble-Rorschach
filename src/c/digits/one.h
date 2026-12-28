#pragma once
#include "../number_base.h"

static const Stroke ONE_HOUR_LEFT_STROKES[] = {
  {110, 10, 110, 110}
};

static const Stroke ONE_HOUR_RIGHT_STROKES[] = {
  {160, 30, 160, 110}
};

static const Stroke ONE_MINUTE_LEFT_STROKES[] = {
  {40, 90, 40, 180}
};

static const Stroke ONE_MINUTE_RIGHT_STROKES[] = {
  {90, 90, 90, 190}
};

static const Digit one_hour_left = {
  ONE_HOUR_LEFT_STROKES, ARRAY_LENGTH(ONE_HOUR_LEFT_STROKES)
};
static const Digit one_hour_right = {
  ONE_HOUR_RIGHT_STROKES, ARRAY_LENGTH(ONE_HOUR_RIGHT_STROKES)
};
static const Digit one_minute_left = {
  ONE_MINUTE_LEFT_STROKES, ARRAY_LENGTH(ONE_MINUTE_LEFT_STROKES)
};
static const Digit one_minute_right = {
  ONE_MINUTE_RIGHT_STROKES, ARRAY_LENGTH(ONE_MINUTE_RIGHT_STROKES)
};