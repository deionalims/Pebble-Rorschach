#include <stdlib.h>
#include <string.h>
#include "date_and_battery.h"

static GRect prv_get_date_box(GRect bounds) {
  const int16_t height = 30;
  const int16_t margin_bottom = 4;
  return GRect(0, bounds.size.h - height - margin_bottom, bounds.size.w, height);
}

static void prv_draw_date_text(GContext *ctx, GRect box, const char *text) {
  graphics_context_set_text_color(ctx, GColorBlack);
  graphics_draw_text(ctx, text, fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD), box,
                     GTextOverflowModeTrailingEllipsis, GTextAlignmentCenter, NULL);
}

void draw_date(GContext *ctx, GRect bounds, const struct tm *time, DateFormat format) {
  char text[16];  // "dd/MM/yyyy" + '\0'
  strftime(text, sizeof(text), (format == DATE_FORMAT_MDY) ? "%m/%d/%Y" : "%d/%m/%Y", time);

  const GRect box = prv_get_date_box(bounds);
  const size_t width = box.size.w;
  uint8_t *saved = malloc(width * box.size.h);
  if (!saved) {
    prv_draw_date_text(ctx, box, text);  // not enough memory: plain black text
    return;
  }

  // 1. Save the picture behind the date
  GBitmap *screen = graphics_capture_frame_buffer(ctx);
  if (!screen) {
    free(saved);
    return;
  }
  for (int row = 0; row < box.size.h; row++) {
    const uint8_t *pixels = gbitmap_get_data_row_info(screen, box.origin.y + row).data;
    memcpy(&saved[row * width], pixels, width);
  }
  graphics_release_frame_buffer(ctx, screen);

  // 2. Draw the date alone, on a white background
  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_rect(ctx, box, 0, GCornerNone);
  prv_draw_date_text(ctx, box, text);

  // 3. Put the picture back, with its colors inverted where there is text
  screen = graphics_capture_frame_buffer(ctx);
  if (!screen) {
    free(saved);
    return;
  }
  const uint8_t white = GColorWhite.argb;
  const uint8_t black = GColorBlack.argb;
  for (int row = 0; row < box.size.h; row++) {
    uint8_t *pixels = gbitmap_get_data_row_info(screen, box.origin.y + row).data;
    for (size_t x = 0; x < width; x++) {
      const uint8_t behind = saved[row * width + x];
      const bool is_text = pixels[x] != white;
      if (is_text) {
        pixels[x] = (behind == black) ? white : black;
      } else {
        pixels[x] = behind;
      }
    }
  }
  graphics_release_frame_buffer(ctx, screen);
  free(saved);
}

void draw_battery_gauge(GContext *ctx, GRect bounds) {
  const int16_t width = 32;
  const int16_t height = 14;
  const int16_t margin = 8;
  const int16_t border = 2;

  const GRect outline = GRect(bounds.size.w - width - margin, margin, width, height);
  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_rect(ctx, outline, 0, GCornerNone);
  graphics_context_set_stroke_color(ctx, GColorBlack);
  graphics_context_set_stroke_width(ctx, border);
  graphics_draw_rect(ctx, outline);

  // The gauge moves in steps of 10%
  const int percent = battery_state_service_peek().charge_percent;
  const int steps = (percent > 100) ? 10 : percent / 10;
  const int16_t full_width = width - 2 * border;
  const GRect level = GRect(
    outline.origin.x + border,
    outline.origin.y + border,
    full_width * steps / 10,
    height - 2 * border
  );
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_rect(ctx, level, 0, GCornerNone);
}
