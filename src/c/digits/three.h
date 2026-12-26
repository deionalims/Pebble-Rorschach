#pragma once
#include "../number_base.h"

static const RorschachSegment THREE_HOUR_RIGHT_SEGMENTS[] = {
  {140, 190, 30, 0, 0, false, false},
  {30, 90, 190, 0, 0, true, false},
  {140, 190, 90, 0, 0, false, false},
  {160, 190, 60, 0, 0, false, false},
};

static const RorschachSegment THREE_HOUR_RIGHT_LONG_SEGMENTS[] = {
  {110, 160, 30, 0, 0, false, false},
  {30, 90, 160, 0, 0, true, false},
  {110, 160, 90, 0, 0, false, false},
  {130, 190, 60, 0, 0, false, false},
};

static const RorschachSegment THREE_MINUTE_LEFT_SEGMENTS[] = {
  {10, 40, 110, 0, 0, false, false},
  {110, 170, 40, 0, 0, true, false},
  {20, 60, 140, 0, 0, false, false},
  {10, 40, 170, 0, 0, false, false},
};

static const RorschachSegment THREE_MINUTE_LEFT_LONG_SEGMENTS[] = {
  {10, 70, 110, 0, 0, false, false},
  {110, 170, 70, 0, 0, true, false},
  {40, 80, 140, 0, 0, false, false},
  {10, 70, 170, 0, 0, false, false},
};

static const RorschachSegment THREE_MINUTE_RIGHT_SEGMENTS[] = {
  {40, 90, 110, 0, 0, false, false},
  {110, 180, 90, 0, 0, true, false},
  {40, 90, 180, 0, 0, false, false},
  {60, 100, 150, 0, 0, false, false},
};

static const RorschachDigitData three_hour_right = { THREE_HOUR_RIGHT_SEGMENTS, ARRAY_LENGTH(THREE_HOUR_RIGHT_SEGMENTS) };
static const RorschachDigitData three_hour_right_long = { THREE_HOUR_RIGHT_LONG_SEGMENTS, ARRAY_LENGTH(THREE_HOUR_RIGHT_LONG_SEGMENTS) };
static const RorschachDigitData three_minute_left = { THREE_MINUTE_LEFT_SEGMENTS, ARRAY_LENGTH(THREE_MINUTE_LEFT_SEGMENTS) };
static const RorschachDigitData three_minute_left_long = { THREE_MINUTE_LEFT_LONG_SEGMENTS, ARRAY_LENGTH(THREE_MINUTE_LEFT_LONG_SEGMENTS) };
static const RorschachDigitData three_minute_right = { THREE_MINUTE_RIGHT_SEGMENTS, ARRAY_LENGTH(THREE_MINUTE_RIGHT_SEGMENTS) };