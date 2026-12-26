#pragma once
#include "../number_base.h"

static const RorschachSegment ONE_HOUR_LEFT_SEGMENTS[] = {
  {10, 110, 110, 0, 0, true, false}
};

static const RorschachSegment ONE_HOUR_RIGHT_SEGMENTS[] = {
  {30, 110, 160, 0, 0, true, false}
};

static const RorschachSegment ONE_MINUTE_LEFT_SEGMENTS[] = {
  {90, 180, 40, 0, 0, true, false}
};

static const RorschachSegment ONE_MINUTE_RIGHT_SEGMENTS[] = {
  {90, 190, 90, 0, 0, true, false}
};

static const RorschachDigitData one_hour_left = {
  ONE_HOUR_LEFT_SEGMENTS, ARRAY_LENGTH(ONE_HOUR_LEFT_SEGMENTS)
};
static const RorschachDigitData one_hour_right = {
  ONE_HOUR_RIGHT_SEGMENTS, ARRAY_LENGTH(ONE_HOUR_RIGHT_SEGMENTS)
};
static const RorschachDigitData one_minute_left = {
  ONE_MINUTE_LEFT_SEGMENTS, ARRAY_LENGTH(ONE_MINUTE_LEFT_SEGMENTS)
};
static const RorschachDigitData one_minute_right = {
  ONE_MINUTE_RIGHT_SEGMENTS, ARRAY_LENGTH(ONE_MINUTE_RIGHT_SEGMENTS)
};