# Arduino Dino Runner Game

A Chrome Dinosaur-inspired endless runner game developed using an Arduino-compatible microcontroller and a 16x2 character LCD display.

The player controls a pixel-art dinosaur that must jump over moving obstacles. The objective is to avoid collisions and achieve the highest possible score.

## Project Overview

The game runs entirely on a 16x2 LCD display. Custom characters are created using the LCD's character generation functionality to represent the dinosaur and obstacles.

A push button is used to control the dinosaur's jumping action, while the game continuously updates obstacle positions and checks for collisions.

## Hardware Components

- Arduino-compatible microcontroller
- 16x2 LCD display
- Push button
- Connecting wires
- Breadboard

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| LCD RS | 2 |
| LCD Enable | 3 |
| LCD D4 | 5 |
| LCD D5 | 6 |
| LCD D6 | 7 |
| LCD D7 | 9 |
| Push Button | 8 |

The push button uses the internal `INPUT_PULLUP` configuration.

## Software Implementation

**1. Custom LCD Characters**

The `LiquidCrystal` library is used to create custom pixel characters for the dinosaur and obstacles using `lcd.createChar()`.

**2. Jump Mechanism**

The dinosaur moves between the upper and lower LCD rows.

- A button press triggers a jump.
- The dinosaur remains in the air for approximately 800 ms.
- After this interval, it returns to the ground.

**3. Obstacle Movement**

Three obstacles move horizontally across the display.

- Obstacle positions are stored in an array.
- Their positions are updated approximately every 300 ms.
- Obstacles are repositioned when they leave the display.

**4. Collision Detection**

The game checks whether an obstacle reaches the dinosaur's horizontal position.

- If the dinosaur is on the ground, a collision ends the game.
- If the dinosaur is jumping, the obstacle is avoided and the score increases.

**5. Time-Based Game Loop**

The Arduino `millis()` function is used to control jumping and obstacle movement without relying on blocking `delay()` calls.

## Game Logic

1. The player presses the button to start.
2. Obstacles begin moving from right to left.
3. The player jumps to avoid obstacles.
4. Successful jumps increase the score.
5. A collision triggers the Game Over screen.

## Key Concepts Demonstrated

- Embedded C/C++ programming
- Digital input handling
- LCD interfacing
- Custom character generation
- Array-based obstacle management
- Collision detection
- Time-based event scheduling using `millis()`

## Future Improvements

- Add increasing difficulty over time.
- Improve button debouncing.
- Implement a high-score system.
- Add sound effects using a buzzer.
- Improve game state management and restart functionality.

## Author

İpek Koçak

Electrical and Electronics Engineering Student, Bilkent University

## Circuit Diagram

![Circuit Diagram](hardware/circuit_diagram.png)

## Project Images

![Gameplay](images/gameplay.jpg)
