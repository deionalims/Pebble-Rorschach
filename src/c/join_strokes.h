#pragma once
#include <pebble.h>
#include "digits/digit.h"

// Links the digits of the hard mode to each other where their strokes end close together
void join_digits(GContext *ctx, GRect bounds, const PlacedDigit *digits, size_t digit_count);
