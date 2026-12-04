# 🦖 ESP32 Dino Game with OLED Display

### A Chrome-style Dinosaur Runner Game using ESP32 and a 4-Pin I2C OLED Display

Build your own mini Chrome Dinosaur Game using an ESP32, a 4-pin SH1106 I2C OLED display, push buttons, and a buzzer.

This project recreates the classic offline dinosaur running game on a compact 128×64 OLED screen. Jump over cactus obstacles, avoid collisions, and try to achieve the highest score.

**Created by [TechCurious](https://www.techcurious.in/)**

---

## 📺 Project Video & Guide

- **Project Tutorial:** [ESP32 Dino Game on OLED Display](https://www.techcurious.in/projects/dino-games-in-oled-display-using-esp32)
- **Website:** [TechCurious](https://www.techcurious.in/)

## 📌 Project Overview

The ESP32 Dino Game is a small embedded gaming project inspired by the Chrome Dinosaur Game.

The ESP32 controls the OLED display and handles the game logic, including dinosaur movement, jumping physics, obstacle generation, collision detection, scoring, and sound effects.

Two physical push buttons provide game controls, while a buzzer generates sound effects during gameplay.

The game works completely offline. No Wi-Fi or internet connection is required.

## 📸 Project Preview

![ESP32 Dino Game Setup](Images/ESP32%20Dino%20Game%20OLED%20Tutorial%20Setup.png)

## 🔌 Wiring Diagram

![ESP32 Dino Game Wiring](Images/connections%27s.png)
 
## ✨ Features

- Chrome-style pixel dinosaur graphics
- Dinosaur running animation
- Jumping animation with gravity physics
- Random cactus obstacles
- Automatic difficulty progression
- Live score display
- High score tracking during operation
- Buzzer sound effects
- Physical Jump and Restart buttons
- 128×64 OLED graphics
- Completely offline gameplay

## 🧰 Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 Development Board | 1 | Main controller |
| 4-Pin SH1106 I2C OLED Display (128×64) | 1 | Game graphics |
| Push Button | 2 | Jump and Restart controls |
| Buzzer | 1 | Game sound effects |
| Breadboard | 1 | Circuit assembly |
| Jumper Wires | As required | Connections |
| USB Cable | 1 | Programming and power |

## 🏭 PCB Design & Manufacturing

For projects that require custom PCBs, JLCPCB offers [PCB Layout Services](https://jlcpcb.com?from=tclo) to help turn circuit schematics into manufacturing-ready PCB files.

The completed files can then be used to order PCB fabrication or assembly through JLCPCB.

New users can get up to **$123 in coupons** after registration. You can also claim an additional discount coupon for the PCB Layout Service through the [JLCPCB Coupon Center](https://jlcpcb.com/coupon-center?from=tclo_coupon).

## 🔌 Circuit Connections

This version uses a 4-pin I2C OLED display with GND, VCC, SCL, and SDA pins.

### 1. OLED Display

| OLED Pin | ESP32 Pin |
|---|---|
| GND | GND |
| VCC | 3.3V |
| SCL | GPIO 22 |
| SDA | GPIO 21 |

### 2. Jump Button

| Button Connection | ESP32 |
|---|---|
| One side | GPIO 12 |
| Other side | GND |

### 3. Restart Button

| Button Connection | ESP32 |
|---|---|
| One side | GPIO 14 |
| Other side | GND |

### 4. Buzzer

| Buzzer Pin | ESP32 |
|---|---|
| Positive (+) | GPIO 25 |
| Negative (-) | GND |

**Button configuration:** The sketch uses `INPUT_PULLUP`, so each button connects its GPIO pin to GND when pressed. No external pull-up resistor is required for this arrangement.

**Boot warning:** GPIO 12 is an ESP32 strapping pin. Avoid holding the Jump button while powering on or resetting the board, as it can affect booting on some ESP32 boards.

## ⚙️ Software Requirements

- Arduino IDE
- ESP32 board support package
- Adafruit GFX Library
- Adafruit SH110X Library

### Install the Required Libraries

In Arduino IDE, open **Sketch → Include Library → Manage Libraries** and install:

1. **Adafruit GFX Library**
2. **Adafruit SH110X**

The `Wire` library is included with the ESP32 Arduino core.

## 💻 Uploading the Code

1. Connect the ESP32 to your computer using a USB cable.
2. Open `Code/Dino_Game_I2C.ino` in Arduino IDE.
3. Install the libraries listed above.
4. Select your ESP32 board under **Tools → Board**.
5. Select the correct COM port under **Tools → Port**.
6. Verify the wiring and upload the sketch.

### Display Configuration

- Controller: SH1106
- Interface: I2C
- Resolution: 128 × 64 pixels
- I2C address used by the sketch: `0x3C`
- SDA: GPIO 21
- SCL: GPIO 22

**ESP32 Arduino core compatibility:** The supplied sketch uses the LEDC functions `ledcSetup()` and `ledcAttachPin()`, which are available in ESP32 Arduino core 2.x. ESP32 Arduino core 3.x changed the LEDC API, so the buzzer setup and tone calls may need updating if you use core 3.x.

## 🎮 How to Play

1. Power on the ESP32.
2. The OLED displays the Dino Run start screen.
3. Press the **JUMP** button to start the game.
4. During gameplay, press **JUMP** to make the dinosaur jump over cactus obstacles.
5. Avoid colliding with obstacles.
6. Your score increases when obstacles are passed.
7. The game ends when the dinosaur collides with an obstacle.
8. After Game Over, press **JUMP** or **RESTART** to start again.

### Serial Monitor Controls

The sketch also accepts keyboard input through the Arduino IDE Serial Monitor at **115200 baud**:

- Space: Start or jump
- `J` or `j`: Start or jump

## 🧠 Working Principle

### 1. OLED Rendering

The Adafruit SH110X and Adafruit GFX libraries draw the dinosaur, clouds, cactus obstacles, ground, and score on the OLED display.

### 2. Jump Physics

The dinosaur's vertical movement is calculated using vertical velocity and gravity.

### 3. Obstacle Movement

Cactus obstacles move from right to left. When an obstacle leaves the screen, it is repositioned further to the right.

### 4. Collision Detection

The game checks the dinosaur and cactus positions. A detected collision changes the game state to Game Over.

### 5. Scoring and Difficulty

The score increases when obstacles are passed. Game speed gradually increases during play.

### 6. Sound Effects

The buzzer produces different tones for starting, jumping, scoring, and game-over events.

## 🧪 Testing Checklist

After uploading the sketch, verify:

- [ ] OLED displays the Dino Run start screen.
- [ ] Jump button starts the game.
- [ ] Dinosaur jumps when the button is pressed during gameplay.
- [ ] Cactus obstacles move across the display.
- [ ] Score increases after passing obstacles.
- [ ] Buzzer produces sound effects.
- [ ] Game Over appears after a collision.
- [ ] Jump and Restart controls work as described.

## 🛠️ Troubleshooting

| Problem | Things to Check |
|---|---|
| OLED is blank | Check SDA, SCL, VCC, and GND wiring. |
| OLED initialization fails | Confirm the display uses SH1106 and check whether its I2C address is `0x3C`. |
| Jump button does not work | Check GPIO 12, GND, and the button's breadboard placement. |
| Restart button does not work | Check GPIO 14, GND, and the button's breadboard placement. |
| Buzzer has no sound | Check GPIO 25, polarity, buzzer type, and ESP32 core compatibility. |
| LEDC functions cause a compile error | The supplied sketch uses the ESP32 Arduino core 2.x LEDC API. |
| ESP32 does not boot reliably | Ensure the GPIO 12 Jump button is not held during startup. |

## ⚠️ Important Notes

- Power the OLED from 3.3V.
- Check all connections before powering the ESP32.
- Ensure all components share a common GND.
- Avoid short circuits on the breadboard.
- Do not hold the GPIO 12 button during ESP32 startup.
- The high score is stored in RAM only. It is not saved permanently and resets when the ESP32 restarts or loses power.

## 📂 Repository Structure

```text
ESP32-Dino-Game-OLED/
├── README.md
└── Code/
    └── Dino_Game_I2C.ino
```

## 🚀 Final Result

Build your own miniature Chrome Dinosaur Game with an ESP32 and a 4-pin I2C OLED display.

This project combines embedded programming, OLED graphics, button controls, basic game physics, obstacle detection, and sound effects in a compact offline game.

**Build • Code • Experiment • Innovate**

## 👨‍💻 About TechCurious

[TechCurious](https://www.techcurious.in/) shares electronics, robotics, IoT, Arduino, ESP32, DIY experiments, and technology projects.

- Website: https://www.techcurious.in/
- Project page: https://www.techcurious.in/projects/dino-games-in-oled-display-using-esp32

**Created with ❤️ by TechCurious.**
