#pragma once
#include "../number_base.h"

static const RorschachSegment TWO_HOUR_LEFT_SEGMENTS[] = {
  {100, 140, 20, 0, 0, false, false},
  {20, 50, 140, 0, 0, true, false},
  {110, 140, 50, 0, 0, false, false},
  {50, 90, 110, 0, 0, true, false},
  {110, 160, 90, 0, 0, false, false},
};

static const RorschachSegment TWO_HOUR_RIGHT_SEGMENTS[] = {
  {140, 190, 30, 0, 0, false, false},
  {30, 60, 190, 0, 0, true, false},
  {160, 190, 60, 0, 0, false, false},
  {60, 90, 160, 0, 0, true, false},
  {160, 190, 90, 0, 0, false, false},
};

static const RorschachSegment TWO_HOUR_RIGHT_LONG_SEGMENTS[] = {
  {110, 160, 30, 0, 0, false, false},
  {30, 60, 160, 0, 0, true, false},
  {130, 160, 60, 0, 0, false, false},
  {60, 90, 130, 0, 0, true, false},
  {130, 190, 90, 0, 0, false, false},
};

static const RorschachSegment TWO_MINUTE_LEFT_SEGMENTS[] = {
  {10, 40, 110, 0, 0, false, false},
  {110, 140, 40, 0, 0, true, false},
  {10, 40, 140, 0, 0, false, false},
  {140, 170, 10, 0, 0, true, false},
  {10, 60, 170, 0, 0, false, false},
};

static const RorschachSegment TWO_MINUTE_LEFT_BIS_SEGMENTS[] = {
  {10, 40, 110, 0, 0, false, false},
  {110, 140, 40, 0, 0, true, false},
  {10, 40, 140, 0, 0, false, false},
  {140, 170, 10, 0, 0, true, false},
  {10, 90, 170, 0, 0, false, false},
};

static const RorschachSegment TWO_MINUTE_LEFT_LONG_SEGMENTS[] = {
  {10, 70, 110, 0, 0, false, false},
  {110, 140, 70, 0, 0, true, false},
  {40, 70, 140, 0, 0, false, false},
  {140, 170, 40, 0, 0, true, false},
  {40, 90, 170, 0, 0, false, false},
};

static const RorschachSegment TWO_MINUTE_RIGHT_SEGMENTS[] = {
  {40, 90, 110, 0, 0, false, false},
  {110, 150, 90, 0, 0, true, false},
  {60, 90, 150, 0, 0, false, false},
  {150, 180, 60, 0, 0, true, false},
  {60, 100, 180, 0, 0, false, false},
};

static const RorschachDigitData two_hour_left = { TWO_HOUR_LEFT_SEGMENTS, ARRAY_LENGTH(TWO_HOUR_LEFT_SEGMENTS) };
static const RorschachDigitData two_hour_right = { TWO_HOUR_RIGHT_SEGMENTS, ARRAY_LENGTH(TWO_HOUR_RIGHT_SEGMENTS) };
static const RorschachDigitData two_hour_right_long = { TWO_HOUR_RIGHT_LONG_SEGMENTS, ARRAY_LENGTH(TWO_HOUR_RIGHT_LONG_SEGMENTS) };
static const RorschachDigitData two_minute_left = { TWO_MINUTE_LEFT_SEGMENTS, ARRAY_LENGTH(TWO_MINUTE_LEFT_SEGMENTS) };
static const RorschachDigitData two_minute_left_bis = { TWO_MINUTE_LEFT_BIS_SEGMENTS, ARRAY_LENGTH(TWO_MINUTE_LEFT_BIS_SEGMENTS) };
static const RorschachDigitData two_minute_left_long = { TWO_MINUTE_LEFT_LONG_SEGMENTS, ARRAY_LENGTH(TWO_MINUTE_LEFT_LONG_SEGMENTS) };
static const RorschachDigitData two_minute_right = { TWO_MINUTE_RIGHT_SEGMENTS, ARRAY_LENGTH(TWO_MINUTE_RIGHT_SEGMENTS) };