# Retro Snake Game (C++ and Raylib)

A retro-style Snake game developed using C++ and the Raylib graphics library.
This project recreates the classic Snake gameplay with textured graphics, sound effects, and a simple user interface.

---

## Gameplay Preview

![Gameplay](preview.gif)

---

## Features

* Smooth snake movement implemented using the C++ STL deque container
* Textured snake head and body segments
* Random food generation system
* Sound effects for eating food and game over
* Pause and resume functionality
* Game over screen with restart option
* Score tracking system
* Clean retro user interface

---

## Controls

| Key        | Action                           |
| ---------- | -------------------------------- |
| Arrow Keys | Move the snake                   |
| Space      | Pause or resume the game         |
| Enter      | Restart the game after game over |

---

## Technologies Used

* C++
* Raylib Graphics Library
* Standard Template Library (deque)
* Visual Studio Code

---

## Project Structure

```
retro-snake-raylib
│
├── main.cpp
├── Makefile
├── README.md
├── LICENSE.txt
├── preview.jpg
│
├── graphics/
│   ├── snake_head.png
│   ├── snake_body_segment.png
│   └── egg.png
│
├── Sounds/
│   ├── eatbite.mp3
│   ├── aaa.mp3
│   └── click.mp3
│
└── .vscode/
```

---

## How to Run

1. Install the Raylib library.

You can download it from:
https://www.raylib.com/

2. Compile the program.

Example command:

```
g++ main.cpp -o snake -lraylib -lopengl32 -lgdi32 -lwinmm
```

3. Run the executable.

```
./snake
```

---

## Learning Outcomes

Through this project the following concepts were practiced:

* Game loop design
* Collision detection
* Texture rendering in Raylib
* Audio integration in games
* Using STL containers in game development
* Structuring a C++ project

---

## Author

Pranav Bhardwaj
B.Tech Computer Science Engineering Student

GitHub: https://github.com/pranav2020-pixel
