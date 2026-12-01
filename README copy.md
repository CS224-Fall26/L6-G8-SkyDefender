# Sky Defender: Kryptonian Reef

A 2D arcade shooter built with C++17 and SFML 3 for the OOP Final Project (Group 8).

## Team Members & Proposal Allocation

- **Arif Salam (ID: 11718 | GitHub: arif-sultan)**
  - Feature #1: Aircraft Control (`Aircraft.hpp`, `Aircraft.cpp`)
  - Feature #3: Weapon System (`Weapon.hpp`, `Weapon.cpp`, `Projectile.hpp`, `Projectile.cpp`)
  - Feature #5: Power-ups (`PowerUp.hpp`, `PowerUp.cpp`)
  - Feature #9: Stage Progression (`StageManager.hpp`, `StageManager.cpp`)
  - Supporting Coordinate System (`Coordinates.hpp`, `Coordinates.cpp`)
- **Fardeen Felfeli (ID: 10375 | GitHub: FardeenHU)**
  - Feature #2: Enemy Management (`Enemy.h/.cpp`, `Drone.h/.cpp`, `ZigZagDrone.h/.cpp`, `Boss.h/.cpp`, `EnemyFactory.h/.cpp`, `EnemyManager.h/.cpp`)
  - Feature #4 & #6: Collision & Score logic (`Game.cpp` integration)
- **Arjun (ID: 11799 | GitHub: Arjun-Meghwar)**
  - Feature #7: Weapons Hangar (`Hangar.hpp`, `Hangar.cpp`, Hangar UI in `Game.cpp`)
  - Feature #8: Game Screens & State Machine (`Game.hpp`, `Game.cpp`, `main.cpp`)
  - Feature #10: Audio & Visuals (`AudioManager.hpp`, `AudioManager.cpp`, HUD & rendering in `Game.cpp`)
  - Obstacle Entity (`Obstacle.hpp`, `Obstacle.cpp`)

## Build & Run (Windows / MSYS2 MinGW)

### Option 1: One-click script (recommended)
Double-click `build_and_run.bat` or run it from the `L6-G8-SkyDefender-main` terminal:

```cmd
build_and_run.bat
```

### Option 2: Manual commands
Make sure your terminal is in `L6-G8-SkyDefender-main` (NOT inside `src/`), then run:

```cmd
set PATH=C:\msys64\mingw64\bin;%PATH%
g++ -std=c++17 src/*.cpp -Iinclude -o SkyDefender.exe -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
SkyDefender.exe
```

## Controls

| Key | Action |
|---|---|
| Arrow Keys / WASD | Move aircraft |
| Space | Fire equipped weapon |
| B (Gameplay) | Detonate sonic bomb (damages all active enemies and clears enemy shots) |
| ESC | Pause / Return to previous screen |
| V | Mute / Unmute audio |
| Up / Down + Enter | Navigate Main Menu & Weapons Hangar |
| 1, 2, 3, 4 | Quick-select on Main Menu |
| B / Enter (Hangar) | Buy & equip selected weapon |
| E (Hangar) | Equip selected owned weapon |
| R | Restart mission from Pause / Game Over / Victory |
| M | Return to Main Menu from Pause / End screen |
