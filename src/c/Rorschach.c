#include <pebble.h>
#include "bold_layout.h"
#include "date_and_battery.h"
#include "easy_time.h"
#include "hard_time.h"
#include "ink_effect.h"
#include "invert_colors.h"
#include "settings.h"
#include "strokes.h"

#define INK_STROKE_WIDTH 12  // keep it even

static Window *s_window;
static Layer *s_canvas_layer;
static struct tm s_current_time;

static void prv_redraw(void) {
  if (s_canvas_layer) {
    layer_mark_dirty(s_canvas_layer);
  }
}

static int prv_get_display_hour(int hour_24) {
  if (clock_is_24h_style()) {
    return hour_24;
  }
  const int hour_12 = hour_24 % 12;
  return (hour_12 == 0) ? 12 : hour_12;
}

static void prv_draw_time(GContext *ctx, GRect bounds, const Settings *settings) {
  const int hour = prv_get_display_hour(s_current_time.tm_hour);
  const int minute = s_current_time.tm_min;

  // Thin strokes with the ink effect, thick strokes and their own layout without it
  set_stroke_width(settings->ink_effect ? INK_STROKE_WIDTH : BOLD_STROKE_WIDTH);
  set_bold_layout(!settings->ink_effect);

  if (settings->readability == READABILITY_EASY) {
    draw_easy_time(ctx, bounds, hour, minute);
  } else {
    draw_hard_time(ctx, bounds, hour, minute);
  }

  if (settings->ink_effect) {
    apply_ink_effect(ctx, bounds);
  }
}

static void prv_draw_canvas(Layer *layer, GContext *ctx) {
  const GRect bounds = layer_get_bounds(layer);
  const Settings *settings = get_settings();

  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);

  prv_draw_time(ctx, bounds, settings);
  draw_date(ctx, bounds, &s_current_time, settings->date_format);
  draw_battery_gauge(ctx, bounds);

  // Everything above is drawn in black on white: the dark background swaps the finished picture
  if (settings->dark_background) {
    invert_colors(ctx, bounds);
  }
}

static void prv_minute_changed(struct tm *time, TimeUnits units_changed) {
  s_current_time = *time;
  prv_redraw();
}

static void prv_battery_changed(BatteryChargeState charge_state) {
  prv_redraw();
}

static void prv_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  s_canvas_layer = layer_create(layer_get_bounds(window_layer));
  layer_set_update_proc(s_canvas_layer, prv_draw_canvas);
  layer_add_child(window_layer, s_canvas_layer);
}

static void prv_window_unload(Window *window) {
  layer_destroy(s_canvas_layer);
  s_canvas_layer = NULL;
}

static void prv_init(void) {
  load_settings();

  const time_t now = time(NULL);
  s_current_time = *localtime(&now);

  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers){
    .load = prv_window_load,
    .unload = prv_window_unload,
  });
  window_stack_push(s_window, true);

  tick_timer_service_subscribe(MINUTE_UNIT, prv_minute_changed);
  battery_state_service_subscribe(prv_battery_changed);
  listen_to_settings(prv_redraw);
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
