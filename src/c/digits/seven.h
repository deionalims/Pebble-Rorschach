#pragma once
#include "../number_base.h"

static const RorschachSegment SEVEN_HOUR_RIGHT_SEGMENTS[] = {
  {140, 180, 30, 0, 0, false, false},
  {30, 110, 180, 0, 0, true, false},
  {160, 190, 60, 0, 0, false, false},
};

static const RorschachSegment SEVEN_HOUR_RIGHT_LONG_SEGMENTS[] = {
  {110, 160, 30, 0, 0, false, false},
  {30, 110, 160, 0, 0, true, false},
  {130, 190, 60, 0, 0, false, false},
};

static const RorschachSegment SEVEN_MINUTE_RIGHT_SEGMENTS[] = {
  {40, 90, 110, 0, 0, false, false},
  {110, 190, 90, 0, 0, true, false},
  {60, 100, 150, 0, 0, false, false},
};

static const RorschachDigitData seven_hour_right = { SEVEN_HOUR_RIGHT_SEGMENTS, ARRAY_LENGTH(SEVEN_HOUR_RIGHT_SEGMENTS) };
static const RorschachDigitData seven_hour_right_long = { SEVEN_HOUR_RIGHT_LONG_SEGMENTS, ARRAY_LENGTH(SEVEN_HOUR_RIGHT_LONG_SEGMENTS) };
static const RorschachDigitData seven_minute_right = { SEVEN_MINUTE_RIGHT_SEGMENTS, ARRAY_LENGTH(SEVEN_MINUTE_RIGHT_SEGMENTS) };