#include "bold_layout.h"

#define CENTER_X 100

// How far the hours move up and the minutes move down
#define BOLD_SHIFT_Y       2  // rows near the middle of the screen
#define BOLD_SHIFT_Y_OUTER 6  // top rows of the hours, bottom rows of the minutes

// Only the hour "7" uses x = 180: push it out to stay clear of x = 160
#define SEVEN_X      180
#define BOLD_SEVEN_X 188

static bool s_enabled = false;

// New distance from the vertical center line, for each original distance.
// Both halves of the screen use it, so the symmetry is preserved.
static const int16_t BOLD_DISTANCE[] = {
  0,   //   0: on the center line
  12,  //  10: inner column (x = 90 / 110)
  22,  //  20: stroke end only (x = 80)
  36,  //  30: inner column next to a "1" (x = 70 / 130)
  38,  //  40: x = 60 / 140
  50,  //  50: unused
  62,  //  60: x = 40 / 160
  70,  //  70: unused
  78,  //  80: stroke end only (x = 20)
  88,  //  90: outer column (x = 10 / 190)
};

static int16_t prv_bold_x(int16_t x) {
  if (x == SEVEN_X) {
    return BOLD_SEVEN_X;
  }
  const int16_t distance = abs(x - CENTER_X);
  const size_t i = distance / 10;
  if (distance % 10 != 0 || i >= ARRAY_LENGTH(BOLD_DISTANCE)) {
    return x;  // not on the 10 px grid: leave it in place
  }
  return (x < CENTER_X) ? CENTER_X - BOLD_DISTANCE[i] : CENTER_X + BOLD_DISTANCE[i];
}

static int16_t prv_bold_y(int16_t y, bool is_hour) {
  if (is_hour) {
    return y - ((y <= 40) ? BOLD_SHIFT_Y_OUTER : BOLD_SHIFT_Y);
  }
  return y + ((y >= 170) ? BOLD_SHIFT_Y_OUTER : BOLD_SHIFT_Y);
}

void set_bold_layout(bool enabled) {
  s_enabled = enabled;
}

GPoint apply_layout(GPoint point, bool is_hour) {
  if (!s_enabled) {
    return point;
  }
  return GPoint(prv_bold_x(point.x), prv_bold_y(point.y, is_hour));
}
