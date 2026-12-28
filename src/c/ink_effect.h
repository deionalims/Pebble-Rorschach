#pragma once
#include <pebble.h>

// Blurs the black shapes so that they flow together
void apply_ink_effect(GContext *ctx, GRect bounds);
