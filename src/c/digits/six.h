#pragma once
#include "../number_base.h"

static const RorschachSegment SIX_HOUR_RIGHT_SEGMENTS[] = {
  {160, 190, 30, 0, 0, false, false},
  {30, 90, 160, 0, 0, true, false},
  {160, 60, 0, 30, 30, false, true},
};

static const RorschachSegment SIX_HOUR_RIGHT_LONG_SEGMENTS[] = {
  {130, 190, 30, 0, 0, false, false},
  {30, 90, 130, 0, 0, true, false},
  {130, 60, 0, 30, 30, false, true},
};

static const RorschachSegment SIX_MINUTE_RIGHT_SEGMENTS[] = {
  {60, 100, 110, 0, 0, false, false},
  {110, 180, 60, 0, 0, true, false},
  {60, 150, 0, 30, 30, false, true},
};

static const RorschachDigitData six_hour_right = { SIX_HOUR_RIGHT_SEGMENTS, ARRAY_LENGTH(SIX_HOUR_RIGHT_SEGMENTS) };
static const RorschachDigitData six_hour_right_long = { SIX_HOUR_RIGHT_LONG_SEGMENTS, ARRAY_LENGTH(SIX_HOUR_RIGHT_LONG_SEGMENTS) };
static const RorschachDigitData six_minute_right = { SIX_MINUTE_RIGHT_SEGMENTS, ARRAY_LENGTH(SIX_MINUTE_RIGHT_SEGMENTS) };