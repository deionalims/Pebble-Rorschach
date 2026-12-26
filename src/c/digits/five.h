#pragma once
#include "../number_base.h"

static const RorschachSegment FIVE_HOUR_RIGHT_SEGMENTS[] = {
  {160, 190, 30, 0, 0, false, false},
  {30, 60, 160, 0, 0, true, false},
  {160, 190, 60, 0, 0, false, false},
  {60, 90, 190, 0, 0, true, false},
  {140, 190, 90, 0, 0, false, false},
};

static const RorschachSegment FIVE_HOUR_RIGHT_LONG_SEGMENTS[] = {
  {130, 190, 30, 0, 0, false, false},
  {30, 60, 130, 0, 0, true, false},
  {130, 160, 60, 0, 0, false, false},
  {60, 90, 160, 0, 0, true, false},
  {110, 160, 90, 0, 0, false, false},
};

static const RorschachSegment FIVE_MINUTE_LEFT_SEGMENTS[] = {
  {10, 60, 110, 0, 0, false, false},
  {110, 140, 10, 0, 0, true, false},
  {10, 40, 140, 0, 0, false, false},
  {140, 170, 40, 0, 0, true, false},
  {10, 40, 170, 0, 0, false, false},
};

static const RorschachSegment FIVE_MINUTE_LEFT_LONG_SEGMENTS[] = {
  {40, 90, 110, 0, 0, false, false},
  {110, 140, 40, 0, 0, true, false},
  {40, 70, 140, 0, 0, false, false},
  {140, 170, 70, 0, 0, true, false},
  {10, 70, 170, 0, 0, false, false},
};

static const RorschachSegment FIVE_MINUTE_RIGHT_SEGMENTS[] = {
  {60, 100, 110, 0, 0, false, false},
  {110, 150, 60, 0, 0, true, false},
  {60, 90, 150, 0, 0, false, false},
  {150, 180, 90, 0, 0, true, false},
  {40, 90, 180, 0, 0, false, false},
};

static const RorschachDigitData five_hour_right = { FIVE_HOUR_RIGHT_SEGMENTS, ARRAY_LENGTH(FIVE_HOUR_RIGHT_SEGMENTS) };
static const RorschachDigitData five_hour_right_long = { FIVE_HOUR_RIGHT_LONG_SEGMENTS, ARRAY_LENGTH(FIVE_HOUR_RIGHT_LONG_SEGMENTS) };
static const RorschachDigitData five_minute_left = { FIVE_MINUTE_LEFT_SEGMENTS, ARRAY_LENGTH(FIVE_MINUTE_LEFT_SEGMENTS) };
static const RorschachDigitData five_minute_left_long = { FIVE_MINUTE_LEFT_LONG_SEGMENTS, ARRAY_LENGTH(FIVE_MINUTE_LEFT_LONG_SEGMENTS) };
static const RorschachDigitData five_minute_right = { FIVE_MINUTE_RIGHT_SEGMENTS, ARRAY_LENGTH(FIVE_MINUTE_RIGHT_SEGMENTS) };