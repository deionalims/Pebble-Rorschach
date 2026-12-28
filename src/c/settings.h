#pragma once
#include <pebble.h>

// The values are the same as in src/pkjs/index.js

typedef enum {
  DATE_FORMAT_DMY = 0,  // dd/MM/yyyy
  DATE_FORMAT_MDY = 1,  // MM/dd/yyyy
} DateFormat;

// How easy the time is to read
typedef enum {
  READABILITY_EASY = 0,
  READABILITY_HARD = 1,
} Readability;

typedef struct {
  DateFormat date_format;
  bool ink_effect;
  Readability readability;
  bool dark_background;  // white numbers on black
} Settings;

const Settings *get_settings(void);

// Reads the settings saved on the watch
void load_settings(void);

// Receives the settings sent by the phone, saves them, then calls on_change
void listen_to_settings(void (*on_change)(void));
