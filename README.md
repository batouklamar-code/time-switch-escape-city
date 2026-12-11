# Time-Switch Escape City 🕹️

A 2D puzzle game built with **C++ and OpenGL (GLUT)**. The player travels through the history of computing (the 1940s, the 2020s and the future), avoids enemies and solves a challenge in each era to unlock the next one.

Team project for the **Computer Graphics (CS2206)** course at Umm Al-Qura University, by **Team LuminaX**.

![Intro screen](screenshots/1-intro.png)

🎥 [Watch the gameplay video](https://drive.google.com/file/d/1PjIjdV7TgcHg2u7zCIp3ahORsMSVfQcG/view?usp=sharing)

## The game

| Era | Mission | Enemy |
|---|---|---|
| **The Past (1940s)** | Deliver the punch card to the mainframe | The original hardware "bug" (a moth) |
| **The Present (2020s)** | Upload data to the cloud | Malware (Petya skull) |
| **The Future (2050s)** | Answer an AI question by walking through the right door | Wrong answers |

Each action gives instant feedback: a green **MISSION SUCCESS** or a red **SYSTEM FAILURE** popup, each with its own sound.

| Past (1940s) | Present (2020s) | Future gate |
|---|---|---|
| ![](screenshots/2-past-1940s.png) | ![](screenshots/3-present-2020s.png) | ![](screenshots/4-future-ai-gate.png) |

| Mission success | System failure | Ending |
|---|---|---|
| ![](screenshots/5-mission-success.png) | ![](screenshots/6-system-failure.png) | ![](screenshots/7-escaped.png) |

## Controls

| Key | Action |
|---|---|
| **Enter** | Start the game / continue after a popup |
| **Arrow keys** | Move the player |

## Graphics techniques used

- **Primitives:** every object (mainframes, server racks, punch card, doors, player) is drawn with `GL_QUADS` and `GL_LINES`
- **Transformations:** translation, **rotation** (the moth enemy) and **scaling** (the server racks)
- **Texture mapping:** BMP images loaded and mapped onto shapes (intro background, moth, malware)
- **Collision detection** between the player, enemies and goals
- **Keyboard input** with `glutKeyboardFunc` and `glutSpecialFunc`
- **Scene management** with a simple state machine (`currentScene`)
- **Sound effects** for each scene, success and failure

![Game flow](docs/game-flow.png)

## Run it (macOS)

1. Open the project in Xcode, or compile from the terminal:
   ```bash
   clang++ src/main.cpp -framework OpenGL -framework GLUT -o time-switch
   ./time-switch
   ```
2. The images and sounds are already in the `assets` folder (see `assets/README.md`). Run the game from the project root so it can find them.

## My part (Lamar Batouk)

- Designed and built the **Past scene (1940s)**
- Developed the **puzzle logic and gameplay mechanics**
- Implemented **player interaction and collision detection**
- Applied **translation** transformations
- Worked on the report and the presentation

## Team LuminaX

Dana Bamaga (team leader), Lamar Batouk, Farah Aljuaid, Ghala Alsharif, Haya Alnefaie

Supervised by Dr. Omniah H. Nagoor.
