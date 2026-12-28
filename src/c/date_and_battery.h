#pragma once
#include <pebble.h>
#include "settings.h"

// Draws the date in white over the black shapes, and in black elsewhere
void draw_date(GContext *ctx, GRect bounds, const struct tm *time, DateFormat format);

void draw_battery_gauge(GContext *ctx, GRect bounds);
