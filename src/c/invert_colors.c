#include "invert_colors.h"

void invert_colors(GContext *ctx, GRect bounds) {
  GBitmap *screen = graphics_capture_frame_buffer(ctx);
  if (!screen) {
    return;
  }

  // The bits that differ between black and white: flipping them swaps the two colors
  const uint8_t color_bits = GColorBlack.argb ^ GColorWhite.argb;

  for (int y = 0; y < bounds.size.h; y++) {
    uint8_t *pixels = gbitmap_get_data_row_info(screen, y).data;
    for (int x = 0; x < bounds.size.w; x++) {
      pixels[x] ^= color_bits;
    }
  }

  graphics_release_frame_buffer(ctx, screen);
}
