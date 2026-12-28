#pragma once
#include <pebble.h>

// Easy mode: plain digits that never overlap
void draw_easy_time(GContext *ctx, GRect bounds, int hour, int minute);
