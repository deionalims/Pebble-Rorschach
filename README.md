# Rorschach Watchface (Pebble Time 2 / emery)

Watchface symétrique inspirée d'un cadran conceptuel, adaptée en C pour l'écran **200×228 px** (`emery`).

## Aperçu (`emery`)

![Rorschach watchface en 24h sur Pebble Time 2](assets/rorschach_emery_24h.png)

## Fonctionnalités
- Rendu segment par segment avec symétrie horizontale (`src/c/digits/`).
- Date centrée en bas (`dd/MM/yyyy` ou `MM/dd/yyyy`) avec inversion des pixels au croisement des segments.
- Jauge de batterie en haut à droite (granularité de 10 %, vide à 0 %, plein à 100 %).
- Options persistantes via `AppMessage` / Clay : mode d'affichage de l'heure (système, 12h, 24h) et format de date.

## Tests CLI (émulateur `emery`)
```bash
pebble build
pebble install --emulator emery
pebble emu-set-time --emulator emery 13:37:00
pebble send-app-message --emulator emery --int 1=1 2=1
pebble screenshot --emulator emery shot_1337_12h_mdy.png
