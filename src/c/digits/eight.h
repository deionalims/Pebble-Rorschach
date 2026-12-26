#pragma once
#include "../number_base.h"

static const RorschachSegment EIGHT_HOUR_RIGHT_SEGMENTS[] = {
  {160, 30, 0, 30, 60, false, true},
};

static const RorschachSegment EIGHT_HOUR_RIGHT_LONG_SEGMENTS[] = {
  {130, 30, 0, 30, 60, false, true},
};

static const RorschachSegment EIGHT_MINUTE_RIGHT_SEGMENTS[] = {
  {60, 110, 0, 30, 70, false, true},
};

static const RorschachDigitData eight_hour_right = { EIGHT_HOUR_RIGHT_SEGMENTS, ARRAY_LENGTH(EIGHT_HOUR_RIGHT_SEGMENTS) };
static const RorschachDigitData eight_hour_right_long = { EIGHT_HOUR_RIGHT_LONG_SEGMENTS, ARRAY_LENGTH(EIGHT_HOUR_RIGHT_LONG_SEGMENTS) };
static const RorschachDigitData eight_minute_right = { EIGHT_MINUTE_RIGHT_SEGMENTS, ARRAY_LENGTH(EIGHT_MINUTE_RIGHT_SEGMENTS) };