#pragma once
#include <pebble.h>
#include "digits/digit.h"

// Joins the open ends of different digits when they are close to each other, and the vertical
// open ends of the outer column with the stroke they point at
void join_open_ends(GContext *ctx, GRect bounds, const Digit *const *digits,
                    const bool *is_hour, size_t count);
