# Time-Switch Escape City: Computing Evolution

**Time-Switch Escape City** is an interactive 2D educational puzzle game built in **C++** using **OpenGL** and **GLUT**[cite: 4, 7]. Players travel across key eras of computing history—from 1940s mainframes to 2020s cloud data centers and a 2050s AI-driven future—solving era-specific challenges and avoiding obstacles to escape[cite: 4, 5, 13].

Developed by **Team LuminaX** for **CS2206 - Computer Graphics** at **Umm Al-Qura University**.

---

## 🎮 Gameplay & Stages

Players navigate through five distinct scenes managed via state transitions (`currentScene`), receiving real-time audio and visual feedback (`MISSION SUCCESS!` / `SYSTEM FAILURE!`)[cite: 7, 14]:

1. **Intro Scene:** Features a pixel-art cityscape, game title, instructions, and introductory background audio[cite: 5, 10].
2. **Stage 1 — The Past (1940s Mainframe Era):** Navigate early mainframe structures to deliver a **punch card** while avoiding a literal **hardware bug** (moth obstacle)[cite: 5, 11].
3. **Stage 2 — The Present (2020s Data Center Era):** Traverse modern server racks to upload data to the **Cloud** while evading **malware** obstacles[cite: 5, 12].
4. **Stage 3 — The Future (2050s AI Era):** Solve an Artificial Intelligence challenge by guiding the character to the door corresponding to the correct answer (*Neural Networks*)[cite: 13].
5. **Ending Scene:** Displays the final `"YOU ESCAPED!"` completion screen upon conquering all eras[cite: 5, 15].

---

## 🕹️ Controls

| Key | Action |
| :--- | :--- |
| **Arrow Keys** (`↑` `↓` `←` `→`) | Move the player character across the scene[cite: 5, 7] |
| **ENTER** | Start the game, advance to the next stage, or retry after a failure[cite: 5, 7] |

---

## 🛠️ Technical Highlights & Graphics Concepts

* **Language & Libraries:** C++, OpenGL, GLUT[cite: 7]
* **2D Geometric Transformations:**
  * **Translation:** Real-time player movement and object positioning[cite: 8].
  * **Scaling:** Proportional resizing of scene elements (such as server racks and obstacles)[cite: 8, 12].
  * **Rotation:** Visual orientation adjustments for graphical elements[cite: 8].
* **Texture Mapping:** Custom `.bmp` textures applied to backgrounds, obstacles, doors, and environmental assets for a pixel-art-inspired aesthetic[cite: 4, 8].
* **Collision Detection:** Bounding checks that trigger win/loss states and popup banners upon reaching targets or hitting hazards[cite: 5, 8, 14].
* **Audio Integration:** Automated background voiceover and event-driven sound effects (integrated via `afplay` on macOS)[cite: 8, 17].

---

## 🚀 Getting Started

### Prerequisites
* A C++ compiler (`g++` or `clang++`)[cite: 7]
* **OpenGL** and **GLUT** (or FreeGLUT) libraries installed[cite: 4, 7]
* *Note:* Audio playback currently utilizes macOS's built-in `afplay` utility. If compiling on Windows or Linux, update the audio system calls accordingly (e.g., `PlaySound` on Windows or `aplay`/`mpg123` on Linux).
