#include <stdlib.h>
#include <string.h>
#include "date_and_battery.h"

static void prv_draw_date_text(GContext *ctx, GRect bounds, const char *text) {
  const GFont font = fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD);
  const int16_t height = 30;
  const int16_t margin_bottom = 4;
  GRect date_rect = GRect(0, bounds.size.h - height - margin_bottom, bounds.size.w, height);

  graphics_context_set_text_color(ctx, GColorBlack);
  graphics_draw_text(
    ctx,
    text,
    font,
    date_rect,
    GTextOverflowModeTrailingEllipsis,
    GTextAlignmentCenter,
    NULL
  );
}

void draw_date(GContext *ctx, GRect bounds, const struct tm *time, DateFormat format) {
  char text[16];  // "dd/MM/yyyy" + '\0'
  strftime(text, sizeof(text), (format == DATE_FORMAT_MDY) ? "%m/%d/%Y" : "%d/%m/%Y", time);

  GBitmap *fb = graphics_capture_frame_buffer(ctx);
  if (!fb) {
    return;
  }

  if (gbitmap_get_format(fb) != GBitmapFormat8Bit) {
    graphics_release_frame_buffer(ctx, fb);
    prv_draw_date_text(ctx, bounds, text);
    return;
  }

  const int16_t w = bounds.size.w;
  const int16_t h = bounds.size.h;
  const int16_t text_h = 30;
  const int16_t margin_bottom = 4;
  const int16_t y_start = h - text_h - margin_bottom;
  const int16_t y_end = y_start + text_h;

  const size_t area = (size_t)w * (size_t)text_h;
  uint8_t *orig = malloc(area);
  uint8_t *glyph = calloc(area, 1);
  if (!orig || !glyph) {
    free(orig);
    free(glyph);
    graphics_release_frame_buffer(ctx, fb);
    return;
  }

  const uint8_t white_px = GColorWhite.argb;
  const uint8_t black_px = GColorBlack.argb;

  memset(orig, white_px, area);
  for (int16_t y = y_start; y < y_end; y++) {
    if (y < 0 || y >= h) continue;
    GBitmapDataRowInfo info = gbitmap_get_data_row_info(fb, y);
    for (int16_t x = info.min_x; x <= info.max_x && x < w; x++) {
      if (x < 0) continue;
      orig[(size_t)(y - y_start) * (size_t)w + (size_t)x] = info.data[x];
    }
  }
  graphics_release_frame_buffer(ctx, fb);

  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_rect(ctx, GRect(0, y_start, w, text_h), 0, GCornerNone);
  prv_draw_date_text(ctx, bounds, text);

  fb = graphics_capture_frame_buffer(ctx);
  if (!fb) {
    free(orig);
    free(glyph);
    return;
  }

  for (int16_t y = y_start; y < y_end; y++) {
    if (y < 0 || y >= h) continue;
    GBitmapDataRowInfo info = gbitmap_get_data_row_info(fb, y);
    for (int16_t x = info.min_x; x <= info.max_x && x < w; x++) {
      if (x < 0) continue;
      if (info.data[x] != white_px) {
        glyph[(size_t)(y - y_start) * (size_t)w + (size_t)x] = 1;
      }
    }
  }

  for (int16_t y = y_start; y < y_end; y++) {
    if (y < 0 || y >= h) continue;
    GBitmapDataRowInfo info = gbitmap_get_data_row_info(fb, y);
    for (int16_t x = info.min_x; x <= info.max_x && x < w; x++) {
      if (x < 0) continue;
      const size_t idx = (size_t)(y - y_start) * (size_t)w + (size_t)x;
      const uint8_t src = orig[idx];
      if (glyph[idx]) {
        info.data[x] = (src == black_px) ? white_px : black_px;
      } else {
        info.data[x] = src;
      }
    }
  }

  free(glyph);
  free(orig);
  graphics_release_frame_buffer(ctx, fb);
}

void draw_battery_gauge(GContext *ctx, GRect bounds) {
  BatteryChargeState state = battery_state_service_peek();
  uint8_t pct = state.charge_percent;
  if (pct > 100) {
    pct = 100;
  }

  const int16_t steps = pct / 10;

  const int16_t width = 32;
  const int16_t height = 14;
  const int16_t margin_x = 8;
  const int16_t margin_y = 8;
  const int16_t border = 2;

  GRect outer = GRect(
    bounds.size.w - width - margin_x,
    margin_y,
    width,
    height
  );

  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_rect(ctx, outer, 0, GCornerNone);

  graphics_context_set_stroke_color(ctx, GColorBlack);
  graphics_context_set_stroke_width(ctx, border);
  graphics_draw_rect(ctx, outer);

  if (steps > 0) {
    const int16_t inner_x = outer.origin.x + border;
    const int16_t inner_y = outer.origin.y + border;
    const int16_t inner_w = width - (border * 2);
    const int16_t inner_h = height - (border * 2);

    int16_t fill_w = (steps == 10)
      ? inner_w
      : (inner_w * steps) / 10;

    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, GRect(inner_x, inner_y, fill_w, inner_h), 0, GCornerNone);
  }
}
