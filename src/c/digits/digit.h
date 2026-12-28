#pragma once
#include "../strokes.h"

// A hand-drawn digit of the hard mode.
// The strokes of the hours are in the top right of the screen, where they are read.
// The strokes of the minutes are in the bottom left.
typedef struct {
  const Stroke *strokes;
  size_t count;
} Digit;

// One of the four digits of the current time
typedef struct {
  const Digit *digit;
  bool is_hour;
} PlacedDigit;
