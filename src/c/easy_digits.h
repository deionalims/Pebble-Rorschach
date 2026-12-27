#pragma once
#include <pebble.h>

// Easy mode: plain digits that never overlap.
// The hard mode is hand-drawn: see digits/.
void rorschach_draw_easy_time(GContext *ctx, GRect bounds, int hour, int minute);
