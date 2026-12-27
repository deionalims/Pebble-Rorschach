#include <pebble.h>
#include <stdlib.h>
#include <string.h>
#include "number_base.h"
#include "digits/zero.h"
#include "digits/one.h"
#include "digits/two.h"
#include "digits/three.h"
#include "digits/four.h"
#include "digits/five.h"
#include "digits/six.h"
#include "digits/seven.h"
#include "digits/eight.h"
#include "digits/nine.h"
#include "ink_effect.h"
#include "bold_layout.h"
#include "easy_digits.h"

#define DEBUG_GRID false

typedef enum {
  DATE_FORMAT_DMY = 0, // dd/MM/yyyy
  DATE_FORMAT_MDY = 1, // MM/dd/yyyy
} DateFormatMode;

// How easy the time is to read. Same values as in src/pkjs/index.js.
typedef enum {
  READABILITY_EASY = 0,
  READABILITY_HARD = 1,
} Readability;

// Keys of the settings saved on the watch. Messages use MESSAGE_KEY_... instead.
enum {
  KEY_DATE_FORMAT = 2,
  KEY_INK_EFFECT = 3,
  KEY_READABILITY = 4,
};

static Window *s_window;
static Layer *s_canvas_layer;
static struct tm s_current_time;
static char s_date_buffer[16]; // "dd/MM/yyyy" + '\0'

static DateFormatMode s_date_format = DATE_FORMAT_DMY;

static bool s_ink_effect = true;

static Readability s_readability = READABILITY_HARD;

static int prv_get_display_hour(int hour_24) {
  if (clock_is_24h_style()) {
    return hour_24;
  }
  int h12 = hour_24 % 12;
  return (h12 == 0) ? 12 : h12;
}

static void prv_update_date_buffer(const struct tm *t) {
  const char *fmt = (s_date_format == DATE_FORMAT_MDY) ? "%m/%d/%Y" : "%d/%m/%Y";
  strftime(s_date_buffer, sizeof(s_date_buffer), fmt, t);
}

// Hard mode: hand-drawn digits, with variants depending on their neighbour
static void prv_draw_hard_time(GContext *ctx, GRect bounds, const struct tm *t) {
  const int display_hour = prv_get_display_hour(t->tm_hour);
  const int hour_left = display_hour / 10;
  const int hour_right = display_hour % 10;
  const int minute_left = t->tm_min / 10;
  const int minute_right = t->tm_min % 10;

  static const RorschachDigitData *const HOURS_LEFT[3] = {
    &zero_hour_left, &one_hour_left, &two_hour_left
  };

  static const RorschachDigitData *const HOURS_RIGHT[10] = {
    &zero_hour_right, &one_hour_right, &two_hour_right, &three_hour_right, &four_hour_right,
    &five_hour_right, &six_hour_right, &seven_hour_right, &eight_hour_right, &nine_hour_right
  };
  static const RorschachDigitData *const HOURS_RIGHT_LONG[10] = {
    &zero_hour_right_long, &one_hour_right, &two_hour_right_long, &three_hour_right_long, &four_hour_right_long,
    &five_hour_right_long, &six_hour_right_long, &seven_hour_right_long, &eight_hour_right_long, &nine_hour_right_long
  };

  static const RorschachDigitData *const MINUTES_LEFT[6] = {
    &zero_minute_left, &one_minute_left, &two_minute_left,
    &three_minute_left, &four_minute_left, &five_minute_left
  };
  static const RorschachDigitData *const MINUTES_LEFT_LONG[6] = {
    &zero_minute_left_long, &one_minute_left, &two_minute_left_long,
    &three_minute_left_long, &four_minute_left_long, &five_minute_left_long
  };

  static const RorschachDigitData *const MINUTES_RIGHT[10] = {
    &zero_minute_right, &one_minute_right, &two_minute_right, &three_minute_right, &four_minute_right,
    &five_minute_right, &six_minute_right, &seven_minute_right, &eight_minute_right, &nine_minute_right
  };

  const RorschachDigitData *minutes_left;
  if (minute_left == 2 && (minute_right == 4 || minute_right == 7)) {
    minutes_left = &two_minute_left_bis;
  } else {
    minutes_left = (minute_right == 1) ? MINUTES_LEFT_LONG[minute_left] : MINUTES_LEFT[minute_left];
  }

  const RorschachDigitData *const digits[] = {
    HOURS_LEFT[hour_left],
    (hour_left == 1) ? HOURS_RIGHT_LONG[hour_right] : HOURS_RIGHT[hour_right],
    minutes_left,
    MINUTES_RIGHT[minute_right],
  };
  static const bool IS_HOUR[] = { true, true, false, false };

  for (size_t i = 0; i < ARRAY_LENGTH(digits); i++) {
    rorschach_draw_digit(ctx, bounds, *digits[i], IS_HOUR[i]);
  }
  rorschach_join_open_ends(ctx, bounds, digits, IS_HOUR, ARRAY_LENGTH(digits));
}

static void prv_draw_watch_face(GContext *ctx, GRect bounds, const struct tm *t) {
  if (s_readability == READABILITY_EASY) {
    rorschach_draw_easy_time(ctx, bounds, prv_get_display_hour(t->tm_hour), t->tm_min);
  } else {
    prv_draw_hard_time(ctx, bounds, t);
  }
}

static void prv_draw_date_text(GContext *ctx, GRect bounds) {
  const GFont font = fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD);
  const int16_t height = 30;
  const int16_t margin_bottom = 4;
  GRect date_rect = GRect(0, bounds.size.h - height - margin_bottom, bounds.size.w, height);

  graphics_context_set_text_color(ctx, GColorBlack);
  graphics_draw_text(
    ctx,
    s_date_buffer,
    font,
    date_rect,
    GTextOverflowModeTrailingEllipsis,
    GTextAlignmentCenter,
    NULL
  );
}

static void prv_apply_inverted_date_overlay(GContext *ctx, GRect bounds) {
  GBitmap *fb = graphics_capture_frame_buffer(ctx);
  if (!fb) {
    return;
  }

  if (gbitmap_get_format(fb) != GBitmapFormat8Bit) {
    graphics_release_frame_buffer(ctx, fb);
    prv_draw_date_text(ctx, bounds);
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
  prv_draw_date_text(ctx, bounds);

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

static void prv_draw_battery_gauge(GContext *ctx, GRect bounds) {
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

static void prv_battery_handler(BatteryChargeState charge_state) {
  (void)charge_state;
  if (s_canvas_layer) {
    layer_mark_dirty(s_canvas_layer);
  }
}

static void prv_tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  (void)units_changed;
  s_current_time = *tick_time;
  prv_update_date_buffer(&s_current_time);
  if (s_canvas_layer) {
    layer_mark_dirty(s_canvas_layer);
  }
}

// The settings page sends lists as strings, the pebble command can send integers
static int prv_tuple_to_int(const Tuple *t) {
  return (t->type == TUPLE_CSTRING) ? atoi(t->value->cstring) : (int)t->value->int32;
}

static void prv_inbox_received_handler(DictionaryIterator *iter, void *context) {
  (void)context;
  Tuple *t_date = dict_find(iter, MESSAGE_KEY_DateFormatMDY);
  if (t_date) {
    const int val = prv_tuple_to_int(t_date);
    if (val >= DATE_FORMAT_DMY && val <= DATE_FORMAT_MDY) {
      s_date_format = (DateFormatMode)val;
      persist_write_int(KEY_DATE_FORMAT, (int)s_date_format);
      prv_update_date_buffer(&s_current_time);
      if (s_canvas_layer) {
        layer_mark_dirty(s_canvas_layer);
      }
    }
  }

  Tuple *t_ink = dict_find(iter, MESSAGE_KEY_InkEffect);
  if (t_ink) {
    s_ink_effect = t_ink->value->int32 != 0;
    persist_write_bool(KEY_INK_EFFECT, s_ink_effect);
    if (s_canvas_layer) {
      layer_mark_dirty(s_canvas_layer);
    }
  }

  Tuple *t_readability = dict_find(iter, MESSAGE_KEY_Readability);
  if (t_readability) {
    const int val = prv_tuple_to_int(t_readability);
    if (val >= READABILITY_EASY && val <= READABILITY_HARD) {
      s_readability = (Readability)val;
      persist_write_int(KEY_READABILITY, val);
      if (s_canvas_layer) {
        layer_mark_dirty(s_canvas_layer);
      }
    }
  }
}

static void prv_inbox_dropped_handler(AppMessageResult reason, void *context) {
  (void)context;
  APP_LOG(APP_LOG_LEVEL_WARNING, "AppMessage inbox dropped: reason=%d", (int)reason);
}

static void prv_canvas_update_proc(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);

  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);

#if DEBUG_GRID
  rorschach_draw_centered_grid(ctx, bounds, 10);
#endif

  // Thin strokes with the ink effect, thick strokes and their own layout without it
  rorschach_set_stroke_width(s_ink_effect ? 12 : BOLD_STROKE_WIDTH);
  rorschach_set_bold_layout(!s_ink_effect);
  prv_draw_watch_face(ctx, bounds, &s_current_time);
  if (s_ink_effect) {
    rorschach_apply_ink_effect(ctx, bounds);
  }

  prv_apply_inverted_date_overlay(ctx, bounds);
  prv_draw_battery_gauge(ctx, bounds);
}

static void prv_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  s_canvas_layer = layer_create(bounds);
  layer_set_update_proc(s_canvas_layer, prv_canvas_update_proc);
  layer_add_child(window_layer, s_canvas_layer);
}

static void prv_window_unload(Window *window) {
  (void)window;
  layer_destroy(s_canvas_layer);
  s_canvas_layer = NULL;
}

static void prv_init(void) {
  if (persist_exists(KEY_DATE_FORMAT)) {
    int val = persist_read_int(KEY_DATE_FORMAT);
    if (val >= DATE_FORMAT_DMY && val <= DATE_FORMAT_MDY) {
      s_date_format = (DateFormatMode)val;
    }
  }

  if (persist_exists(KEY_INK_EFFECT)) {
    s_ink_effect = persist_read_bool(KEY_INK_EFFECT);
  }

  if (persist_exists(KEY_READABILITY)) {
    const int val = persist_read_int(KEY_READABILITY);
    if (val >= READABILITY_EASY && val <= READABILITY_HARD) {
      s_readability = (Readability)val;
    }
  }

  time_t now = time(NULL);
  s_current_time = *localtime(&now);
  prv_update_date_buffer(&s_current_time);

  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers){
    .load = prv_window_load,
    .unload = prv_window_unload,
  });
  window_stack_push(s_window, true);

  tick_timer_service_subscribe(MINUTE_UNIT, prv_tick_handler);
  battery_state_service_subscribe(prv_battery_handler);

  app_message_register_inbox_received(prv_inbox_received_handler);
  app_message_register_inbox_dropped(prv_inbox_dropped_handler);
  app_message_open(128, 128);
}

static void prv_deinit(void) {
  battery_state_service_unsubscribe();
  tick_timer_service_unsubscribe();
  app_message_deregister_callbacks();
  window_destroy(s_window);
}

int main(void) {
  prv_init();
  app_event_loop();
  prv_deinit();
  return 0;
}