#pragma once
#include "../number_base.h"

static const RorschachSegment FOUR_HOUR_RIGHT_SEGMENTS[] = {
  {30, 70, 160, 0, 0, true, false},
  {160, 190, 70, 0, 0, false, false},
  {40, 110, 190, 0, 0, true, false},
};

static const RorschachSegment FOUR_HOUR_RIGHT_LONG_SEGMENTS[] = {
  {20, 70, 130, 0, 0, true, false},
  {130, 160, 70, 0, 0, false, false},
  {40, 110, 160, 0, 0, true, false},
};

static const RorschachSegment FOUR_MINUTE_LEFT_SEGMENTS[] = {
  {110, 140, 10, 0, 0, true, false},
  {10, 60, 140, 0, 0, false, false},
  {110, 170, 40, 0, 0, true, false},
};

static const RorschachSegment FOUR_MINUTE_LEFT_LONG_SEGMENTS[] = {
  {90, 140, 40, 0, 0, true, false},
  {40, 70, 140, 0, 0, false, false},
  {110, 180, 70, 0, 0, true, false},
};

static const RorschachSegment FOUR_MINUTE_RIGHT_SEGMENTS[] = {
  {110, 150, 60, 0, 0, true, false},
  {60, 100, 150, 0, 0, false, false},
  {110, 190, 90, 0, 0, true, false},
};

static const RorschachDigitData four_hour_right = { FOUR_HOUR_RIGHT_SEGMENTS, ARRAY_LENGTH(FOUR_HOUR_RIGHT_SEGMENTS) };
static const RorschachDigitData four_hour_right_long = { FOUR_HOUR_RIGHT_LONG_SEGMENTS, ARRAY_LENGTH(FOUR_HOUR_RIGHT_LONG_SEGMENTS) };
static const RorschachDigitData four_minute_left = { FOUR_MINUTE_LEFT_SEGMENTS, ARRAY_LENGTH(FOUR_MINUTE_LEFT_SEGMENTS) };
static const RorschachDigitData four_minute_left_long = { FOUR_MINUTE_LEFT_LONG_SEGMENTS, ARRAY_LENGTH(FOUR_MINUTE_LEFT_LONG_SEGMENTS) };
static const RorschachDigitData four_minute_right = { FOUR_MINUTE_RIGHT_SEGMENTS, ARRAY_LENGTH(FOUR_MINUTE_RIGHT_SEGMENTS) };