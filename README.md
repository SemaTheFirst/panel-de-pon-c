# Panel de Pon (C Console Game) 🎮

A console-based puzzle game developed in C, inspired by the classic **Panel de Pon** (also known as Puzzle League or Tetris Attack). Created as a final term project, this application demonstrates proficiency in matrix manipulation, game loop management, and algorithmic logic.

## 🌟 Features

* **Dynamic Grid System:** Players can define custom grid dimensions (NxM) at the start of the game.
* **Two Game Modes:**
    * **Play Mode (P):** The standard game mode with randomly generated blocks and increasing difficulty.
    * **Control Mode (C):** A manual mode designed for testing and debugging, allowing specific block placement.
* **Core Mechanics:**
    * **Swap:** Exchange the positions of two adjacent blocks. (Note: A new row is added from the bottom after every swap).
    * **Blast:** Match 3 or more identical blocks horizontally or vertically to clear them.
    * **Gravity:** Implements a gravity algorithm where blocks fall down to fill empty spaces after a blast.
* **Windows Integration:** Utilizes the `windows.h` library for screen clearing (`cls`) and time delays (`Sleep`) to create a smoother terminal experience.

## 🚀 Installation & Setup

This project is designed to run on **Windows** systems due to the usage of the `<windows.h>` library.

1.  **Clone the repository:**
    ```bash
    git clone https://github.com/SemaTheFirst/panel-de-pon-c.git
    ```
2.  **Navigate to the project directory and compile:**
    You can use any C compiler (like GCC).
    ```bash
    gcc main.c -o paneldepon
    ```
3.  **Run the game:**
    ```bash
    ./paneldepon.exe
    ```

## 🕹️ How to Play

1.  **Start:** Run the executable and enter your desired grid dimensions (e.g., `10 10`).
2.  **Select Mode:** Choose 'P' for Play Mode or 'C' for Control Mode.
3.  **Controls:** During the game, choose an action:
    * **S (Swap):** Enter the coordinates of the block you want to move and its target neighbor.
    * **B (Blast):** Enter the coordinates of a block that is part of a match-3 pattern to clear them.
    * **E (Exit):** Quit the game.
4.  **Game Over:** The game ends if the blocks stack up to the very top row!

## 🛠️ Technical Details

* **Language:** C
* **Libraries:** `<stdio.h>`, `<stdlib.h>`, `<windows.h>`, `<time.h>`
* **Key Concepts:** 2D Array Management, Input Validation, Gravity & Sorting Algorithms.

---
**Developer:** Ayşe Sema Demir
