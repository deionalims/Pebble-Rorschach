#include <stdlib.h>
#include "ink_effect.h"

// Thick fluid look: blur the black shapes, then cut back to pure black and white
#define INK_RADIUS    6    // bigger = rounder, strokes merge more
#define INK_THRESHOLD 76   // out of 169 (13 x 13); lower = thicker fluid

void rorschach_apply_ink_effect(GContext *ctx, GRect bounds) {
  const int w = bounds.size.w;
  const int h = bounds.size.h;

  uint8_t *rows = malloc((size_t)w * h);
  if (!rows) {
    return;  // not enough memory: keep the sharp digits
  }

  GBitmap *fb = graphics_capture_frame_buffer(ctx);
  if (!fb) {
    free(rows);
    return;
  }

  // Pass 1: count the black pixels around each pixel, horizontally
  for (int y = 0; y < h; y++) {
    GBitmapDataRowInfo info = gbitmap_get_data_row_info(fb, y);
    int sum = 0;
    for (int x = -INK_RADIUS; x < w; x++) {
      const int in = x + INK_RADIUS;
      const int out = x - INK_RADIUS - 1;
      if (in < w && info.data[in] == GColorBlack.argb) sum++;
      if (out >= 0 && info.data[out] == GColorBlack.argb) sum--;
      if (x >= 0) rows[y * w + x] = sum;
    }
  }

  // Pass 2: add up vertically, then decide black or white
  for (int x = 0; x < w; x++) {
    int sum = 0;
    for (int y = -INK_RADIUS; y < h; y++) {
      const int in = y + INK_RADIUS;
      const int out = y - INK_RADIUS - 1;
      if (in < h) sum += rows[in * w + x];
      if (out >= 0) sum -= rows[out * w + x];
      if (y < 0) continue;

      GBitmapDataRowInfo info = gbitmap_get_data_row_info(fb, y);
      info.data[x] = (sum >= INK_THRESHOLD) ? GColorBlack.argb : GColorWhite.argb;
    }
  }

  graphics_release_frame_buffer(ctx, fb);
  free(rows);
}