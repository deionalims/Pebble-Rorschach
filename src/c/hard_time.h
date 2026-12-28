#pragma once
#include <pebble.h>

// Hard mode: hand-drawn digits (see digits/) that join each other
void draw_hard_time(GContext *ctx, GRect bounds, int hour, int minute);
