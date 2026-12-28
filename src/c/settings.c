#include <stdlib.h>
#include "settings.h"

// Keys of the settings saved on the watch. Messages use MESSAGE_KEY_... instead.
// Don't change these numbers: users would lose their settings when they update.
enum {
  KEY_DATE_FORMAT = 2,
  KEY_INK_EFFECT = 3,
  KEY_READABILITY = 4,
  KEY_DARK_BACKGROUND = 5,
};

static Settings s_settings = {
  .date_format = DATE_FORMAT_DMY,
  .ink_effect = true,
  .readability = READABILITY_HARD,
  .dark_background = false,
};

static void (*s_on_change)(void);

static bool prv_is_date_format(int value) {
  return value == DATE_FORMAT_DMY || value == DATE_FORMAT_MDY;
}

static bool prv_is_readability(int value) {
  return value == READABILITY_EASY || value == READABILITY_HARD;
}

const Settings *get_settings(void) {
  return &s_settings;
}

void load_settings(void) {
  // An unknown value is ignored: the default one stays
  if (persist_exists(KEY_DATE_FORMAT) && prv_is_date_format(persist_read_int(KEY_DATE_FORMAT))) {
    s_settings.date_format = persist_read_int(KEY_DATE_FORMAT);
  }
  if (persist_exists(KEY_INK_EFFECT)) {
    s_settings.ink_effect = persist_read_bool(KEY_INK_EFFECT);
  }
  if (persist_exists(KEY_READABILITY) && prv_is_readability(persist_read_int(KEY_READABILITY))) {
    s_settings.readability = persist_read_int(KEY_READABILITY);
  }
  if (persist_exists(KEY_DARK_BACKGROUND)) {
    s_settings.dark_background = persist_read_bool(KEY_DARK_BACKGROUND);
  }
}

// The settings page sends lists as strings, the pebble command can send integers
static int prv_tuple_to_int(const Tuple *t) {
  return (t->type == TUPLE_CSTRING) ? atoi(t->value->cstring) : (int)t->value->int32;
}

static void prv_message_received(DictionaryIterator *message, void *context) {
  const Tuple *date_format = dict_find(message, MESSAGE_KEY_DateFormatMDY);
  if (date_format && prv_is_date_format(prv_tuple_to_int(date_format))) {
    s_settings.date_format = prv_tuple_to_int(date_format);
    persist_write_int(KEY_DATE_FORMAT, s_settings.date_format);
  }

  const Tuple *ink_effect = dict_find(message, MESSAGE_KEY_InkEffect);
  if (ink_effect) {
    s_settings.ink_effect = ink_effect->value->int32 != 0;
    persist_write_bool(KEY_INK_EFFECT, s_settings.ink_effect);
  }

  const Tuple *readability = dict_find(message, MESSAGE_KEY_Readability);
  if (readability && prv_is_readability(prv_tuple_to_int(readability))) {
    s_settings.readability = prv_tuple_to_int(readability);
    persist_write_int(KEY_READABILITY, s_settings.readability);
  }

  const Tuple *dark_background = dict_find(message, MESSAGE_KEY_DarkBackground);
  if (dark_background) {
    s_settings.dark_background = dark_background->value->int32 != 0;
    persist_write_bool(KEY_DARK_BACKGROUND, s_settings.dark_background);
  }

  s_on_change();
}

static void prv_message_dropped(AppMessageResult reason, void *context) {
  APP_LOG(APP_LOG_LEVEL_WARNING, "Settings message dropped: reason=%d", (int)reason);
}

void listen_to_settings(void (*on_change)(void)) {
  s_on_change = on_change;
  app_message_register_inbox_received(prv_message_received);
  app_message_register_inbox_dropped(prv_message_dropped);
  app_message_open(128, 128);
}
