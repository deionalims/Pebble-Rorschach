# Rorschach Watchface (Pebble Time 2 / emery)

A symmetrical watchface inspired by a conceptual timepiece, implemented in C for the **200×228 px** (`emery`) display.

## Preview (`emery`)

The same time, **22:49**, in both readability modes:

| | Ink effect off | Ink effect on |
| --- | --- | --- |
| **Easy** | ![Easy mode at 22:49](assets/rorschach_emery_24h_easy.png) | ![Easy mode with ink effect at 22:49](assets/rorschach_emery_24h_easy_ink.png) |
| **Hard** | ![Hard mode at 22:49](assets/rorschach_emery_24h.png) | ![Hard mode with ink effect at 22:49](assets/rorschach_emery_24h_ink.png) |

And with the dark background:

| | Ink effect off | Ink effect on |
| --- | --- | --- |
| **Easy** | ![Easy mode on a dark background at 22:49](assets/rorschach_emery_24h_easy_dark.png) | ![Easy mode with ink effect on a dark background at 22:49](assets/rorschach_emery_24h_easy_ink_dark.png) |
| **Hard** | ![Hard mode on a dark background at 22:49](assets/rorschach_emery_24h_dark.png) | ![Hard mode with ink effect on a dark background at 22:49](assets/rorschach_emery_24h_ink_dark.png) |

## How to Read the Time

- **Hours:** Read the **upper-right** area.
- **Minutes:** Read the **lower-left** area.
- **Symmetry:** Everything else is mirrored symmetry, so you do not need to decode the opposite halves independently.

## Readability

- **Easy:** plain digits that never overlap.
- **Hard** (default): strokes stretch into the neighbouring digits, and open ends that are close to each other join.

## Features

- Light background (default) or dark background, with the colors of the whole screen swapped.
- Segment-by-segment rendering with horizontal symmetry (`src/c/digits/`).
- Bottom-centered date (`dd/MM/yyyy` or `MM/dd/yyyy`) with pixel inversion where segments overlap.
- Top-right battery gauge (10% steps, empty at 0%, full at 100%).
- 12h or 24h display, following the watch's own setting.
- Persistent settings via `AppMessage` / Clay: date format, readability, ink effect and dark background.

## CLI Testing (`emery` emulator)

```bash
pebble build
pebble install --emulator emery
pebble emu-set-time --emulator emery 13:37:00
pebble send-app-message --emulator emery --int 10000=1
pebble screenshot --emulator emery shot_1337_mdy.png
```

Switch the date format (0 = dd/MM/yyyy, 1 = MM/dd/yyyy), the readability (0 = easy, 1 = hard), the ink effect (0 = off, 1 = on) or the dark background (0 = off, 1 = on):

```bash
pebble send-app-message --emulator emery --int 10000=0
pebble send-app-message --emulator emery --int 10002=0
pebble send-app-message --emulator emery --int 10001=0
pebble send-app-message --emulator emery --int 10003=1
```
