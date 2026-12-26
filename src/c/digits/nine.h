#pragma once
#include "../number_base.h"

static const RorschachSegment NINE_HOUR_RIGHT_SEGMENTS[] = {
  {160, 30, 0, 30, 30, false, true},
  {30, 90, 190, 0, 0, true, false},
  {130, 190, 90, 0, 0, false, false},
};

static const RorschachSegment NINE_HOUR_RIGHT_LONG_SEGMENTS[] = {
  {130, 30, 0, 30, 30, false, true},
  {30, 90, 160, 0, 0, true, false},
  {110, 160, 90, 0, 0, false, false},
};

static const RorschachSegment NINE_MINUTE_RIGHT_SEGMENTS[] = {
  {40, 90, 180, 0, 0, false, false},
  {110, 180, 90, 0, 0, true, false},
  {60, 110, 0, 30, 40, false, true},
};

static const RorschachDigitData nine_hour_right = { NINE_HOUR_RIGHT_SEGMENTS, ARRAY_LENGTH(NINE_HOUR_RIGHT_SEGMENTS) };
static const RorschachDigitData nine_hour_right_long = { NINE_HOUR_RIGHT_LONG_SEGMENTS, ARRAY_LENGTH(NINE_HOUR_RIGHT_LONG_SEGMENTS) };
static const RorschachDigitData nine_minute_right = { NINE_MINUTE_RIGHT_SEGMENTS, ARRAY_LENGTH(NINE_MINUTE_RIGHT_SEGMENTS) };