# Maze Quest — Modular C++ SFML Puzzle Game

An interactive, grid-based maze puzzle game built using **C++** and **SFML 2.5**. This project showcases a clean, modular Object-Oriented Programming (OOP) game architecture complete with game state management, smooth delta-time interpolation controls, dynamic patrolling hazards, aspect ratio scaling, and visual particle feedback.

---

## 🎮 Key Features

1. **Modular OOP Architecture**: The codebase is decoupled into dedicated, maintainable components (`Game`, `Player`, `Map`, `Enemy`, and `ParticleSystem`).
2. **Smooth, Cardinal Movement**: Fixed input lag and resolved diagonal wall-phasing by enforcing strict cardinal movement and grid tile position interpolation.
3. **Juicy Particle System**: Spawns visual particles on player movements (cyan trails), goal reach events (green sparkles), and collisions (red damage shards).
4. **Patrolling Hazard Entities**: Level-scaled difficulty introducing patrolling ghost hazards that change directions upon wall collisions.
5. **Window Resizing & Fullscreen**: Press **F11** to toggle true fullscreen. The game employs **letterboxing** to keep the aspect ratio intact and prevent stretched tiles on high-res monitors.
6. **Unique Level Themes**: Levels feature custom-designed visual themes with distinct path and wall colors.

---

## 🛠️ How to Play

* **Arrow Keys**: Move the player.
* **F11**: Toggle Fullscreen.
* **Enter**: Start game (from Main Menu).
* **R**: Restart/Retry (from Game Over or Victory screens).

---

## ⚙️ Compilation & Build Instructions

### Prerequisites
* **C++ Compiler** (e.g., MinGW GCC 6.3+)
* **SFML 2.5** library header and library binaries.

### Compilation Command
In your terminal, navigate to the project directory and run:

```powershell
g++ main.cpp src/*.cpp -o main.exe -IC:/SFML-2.5.1/include -LC:/SFML-2.5.1/lib -static-libgcc -static-libstdc++ -lsfml-graphics -lsfml-window -lsfml-system
```

### Execution
Run the compiled binary:
```powershell
.\main.exe
```

---

## 📦 File Structure

* `main.cpp` — Entry point bootloader.
* `src/`
  * `Config.hpp` — Global game constants and states.
  * `ResourceManager.hpp` — Font caching utilities.
  * `ParticleSystem.hpp` — Visual feedback particles.
  * `Player.hpp` / `Player.cpp` — Player states, movement, and collision inputs.
  * `Enemy.hpp` / `Enemy.cpp` — Patrolling hazard entities.
  * `Map.hpp` / `Map.cpp` — Grids, level details, and theme layouts.
  * `Game.hpp` / `Game.cpp` — State machine manager and viewport handler.
