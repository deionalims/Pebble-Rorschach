#pragma once
#include "../number_base.h"

static const RorschachSegment ZERO_HOUR_LEFT_SEGMENTS[] = {
  {20, 90, 110, 0, 0, true, false},
  {20, 90, 140, 0, 0, true, false},
  {110, 140, 20, 0, 0, false, false},
  {110, 140, 90, 0, 0, false, false},
};

static const RorschachSegment ZERO_HOUR_RIGHT_SEGMENTS[] = {
  {30, 90, 160, 0, 0, true, false},
  {30, 90, 190, 0, 0, true, false},
  {160, 190, 30, 0, 0, false, false},
  {160, 190, 90, 0, 0, false, false},
};

static const RorschachSegment ZERO_HOUR_RIGHT_LONG_SEGMENTS[] = {
  {30, 90, 130, 0, 0, true, false},
  {30, 90, 160, 0, 0, true, false},
  {130, 160, 30, 0, 0, false, false},
  {130, 160, 90, 0, 0, false, false},
};

static const RorschachSegment ZERO_MINUTE_LEFT_SEGMENTS[] = {
  {110, 170, 10, 0, 0, true, false},
  {110, 170, 40, 0, 0, true, false},
  {10, 40, 110, 0, 0, false, false},
  {10, 40, 170, 0, 0, false, false},
};

static const RorschachSegment ZERO_MINUTE_LEFT_LONG_SEGMENTS[] = {
  {110, 170, 40, 0, 0, true, false},
  {110, 170, 70, 0, 0, true, false},
  {40, 70, 110, 0, 0, false, false},
  {40, 70, 170, 0, 0, false, false},
};

static const RorschachSegment ZERO_MINUTE_RIGHT_SEGMENTS[] = {
  {110, 180, 60, 0, 0, true, false},
  {110, 180, 90, 0, 0, true, false},
  {60, 90, 110, 0, 0, false, false},
  {60, 90, 180, 0, 0, false, false},
};

static const RorschachDigitData zero_hour_left = { ZERO_HOUR_LEFT_SEGMENTS, ARRAY_LENGTH(ZERO_HOUR_LEFT_SEGMENTS) };
static const RorschachDigitData zero_hour_right = { ZERO_HOUR_RIGHT_SEGMENTS, ARRAY_LENGTH(ZERO_HOUR_RIGHT_SEGMENTS) };
static const RorschachDigitData zero_hour_right_long = { ZERO_HOUR_RIGHT_LONG_SEGMENTS, ARRAY_LENGTH(ZERO_HOUR_RIGHT_LONG_SEGMENTS) };
static const RorschachDigitData zero_minute_left = { ZERO_MINUTE_LEFT_SEGMENTS, ARRAY_LENGTH(ZERO_MINUTE_LEFT_SEGMENTS) };
static const RorschachDigitData zero_minute_left_long = { ZERO_MINUTE_LEFT_LONG_SEGMENTS, ARRAY_LENGTH(ZERO_MINUTE_LEFT_LONG_SEGMENTS) };
static const RorschachDigitData zero_minute_right = { ZERO_MINUTE_RIGHT_SEGMENTS, ARRAY_LENGTH(ZERO_MINUTE_RIGHT_SEGMENTS) };