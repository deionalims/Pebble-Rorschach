# Rorschach Watchface (Pebble Time 2 / emery)

A symmetrical watchface inspired by a conceptual timepiece, implemented in C for the **200×228 px** (`emery`) display.

## Preview (`emery`)

![Rorschach watchface in 24h mode on Pebble Time 2](assets/rorschach_emery_24h.png)
![Rorschach watchface in 24h mode with ink effect on Pebble Time 2](assets/rorschach_emery_24h_ink.png)
## How to Read the Time

- **Hours:** Read the **upper-right** area.
- **Minutes:** Read the **lower-left** area.
- **Symmetry:** Everything else is mirrored symmetry, so you do not need to decode the opposite halves independently.

## Features

- Segment-by-segment rendering with horizontal symmetry (`src/c/digits/`).
- Bottom-centered date (`dd/MM/yyyy` or `MM/dd/yyyy`) with pixel inversion where segments overlap.
- Top-right battery gauge (10% steps, empty at 0%, full at 100%).
- Persistent settings via `AppMessage` / Clay: time display mode (system, 12h, 24h) and date format.

## CLI Testing (`emery` emulator)

```bash
pebble build
pebble install --emulator emery
pebble emu-set-time --emulator emery 13:37:00
pebble send-app-message --emulator emery --int 1=1 2=1
pebble screenshot --emulator emery shot_1337_12h_mdy.png
```
