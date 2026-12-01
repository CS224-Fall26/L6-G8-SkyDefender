# Game Assets

The game works right away with built-in SFML shapes and silent fallback, and
automatically loads your audio and sprite files as soon as you place them here.

## Audio Files (place directly in `assets/`)

AudioManager automatically checks `.ogg`, `.wav`, and `.mp3` formats:

- Background music: `assets/background.ogg` (or `background.wav` / `background.mp3`)
- Firing sound: `assets/shoot.wav` (or `shoot.ogg` / `shoot.mp3`)

When you run the game, check the terminal output for `[Audio] Playing music...`
and `[Audio] Loaded shoot sound...` to confirm your files loaded.

## Sprite Images (place inside `assets/images/`)

Download free CC0/open-license sprites from OpenGameArt or
`csevier/awesome-open-assets` (see `ASSET_SOURCES.md`) and save them as:

- `assets/images/player.png`     — Player aircraft
- `assets/images/drone.png`      — Standard Drone enemy
- `assets/images/zigzag.png`     — ZigZagDrone enemy
- `assets/images/boss.png`       — Stage 3 Boss enemy
- `assets/images/background.png` — Optional space/reef background image

Each sprite is automatically scaled to match the entity's hitbox size.
If any image is missing, the game draws a clean SFML fallback shape instead.
