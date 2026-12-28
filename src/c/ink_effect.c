#include <stdlib.h>
#include "ink_effect.h"

// Thick fluid look: blur the black shapes, then cut back to pure black and white
#define INK_RADIUS    6    // bigger = rounder, strokes merge more
#define INK_THRESHOLD 76   // out of 169 (13 x 13); lower = thicker fluid

void apply_ink_effect(GContext *ctx, GRect bounds) {
  const int w = bounds.size.w;
  const int h = bounds.size.h;

  // Black pixels around each pixel, on its own row
  uint8_t *row_counts = malloc((size_t)w * h);
  // The same, added up over the rows around the current one
  uint16_t *sums = calloc(w, sizeof(uint16_t));
  GBitmap *screen = (row_counts && sums) ? graphics_capture_frame_buffer(ctx) : NULL;
  if (!screen) {
    free(row_counts);  // not enough memory: keep the sharp digits
    free(sums);
    return;
  }

  // Pass 1: count the black pixels horizontally
  for (int y = 0; y < h; y++) {
    const uint8_t *pixels = gbitmap_get_data_row_info(screen, y).data;
    int count = 0;
    for (int x = -INK_RADIUS; x < w; x++) {
      const int entering = x + INK_RADIUS;
      const int leaving = x - INK_RADIUS - 1;
      if (entering < w && pixels[entering] == GColorBlack.argb) count++;
      if (leaving >= 0 && pixels[leaving] == GColorBlack.argb) count--;
      if (x >= 0) row_counts[y * w + x] = count;
    }
  }

  // Pass 2: add up the rows, then decide black or white
  for (int y = -INK_RADIUS; y < h; y++) {
    const int entering = y + INK_RADIUS;
    const int leaving = y - INK_RADIUS - 1;
    for (int x = 0; x < w; x++) {
      if (entering < h) sums[x] += row_counts[entering * w + x];
      if (leaving >= 0) sums[x] -= row_counts[leaving * w + x];
    }
    if (y < 0) {
      continue;  // above the screen: only fill the sums
    }
    uint8_t *pixels = gbitmap_get_data_row_info(screen, y).data;
    for (int x = 0; x < w; x++) {
      pixels[x] = (sums[x] >= INK_THRESHOLD) ? GColorBlack.argb : GColorWhite.argb;
    }
  }

  graphics_release_frame_buffer(ctx, screen);
  free(row_counts);
  free(sums);
}
