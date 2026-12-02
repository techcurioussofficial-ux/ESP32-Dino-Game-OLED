// ============================================================
//  Chrome Dino Game - Better Pixel Graphics
//  ESP32 + 4-pin OLED (I2C) + Buzzer + Buttons
//  Offline (no internet)
//
//  OLED: GND->GND  VCC->3.3V  SCL->22  SDA->21
//  JUMP:     GPIO 12 -- button -- GND
//  RESTART:  GPIO 14 -- button -- GND
//  BUZZER:   GPIO 25 --(+)  (-)-- GND
// ============================================================

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// I2C pins
#define OLED_SDA 21
#define OLED_SCL 22
#define OLED_RESET -1

#define BTN_JUMP    12
#define BTN_RESTART 14
#define BUZZER_PIN  25
#define BUZZ_CH     0

// SH1106 I2C
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---- Sound ----
void beep(int freq, int ms) {
  ledcWriteTone(BUZZ_CH, freq);
  delay(ms);
  ledcWriteTone(BUZZ_CH, 0);
}
void soundJump() {
  beep(900, 35);
  beep(1300, 25);
}
void soundGameOver() {
  beep(400, 100);
  delay(30);
  beep(280, 140);
  delay(30);
  beep(180, 180);
}
void soundStart() {
  beep(700, 40);
  beep(1000, 40);
  beep(1400, 60);
}
void soundScore() {
  beep(1500, 20);
}

// ---- Graphics ----
void drawDino(int x, int y, bool jumping, int runFrame) {
  display.drawLine(x + 1, y + 6, x + 1, y + 8, SH110X_WHITE);
  display.drawLine(x + 2, y + 8, x + 2, y + 10, SH110X_WHITE);
  display.drawLine(x + 3, y + 9, x + 3, y + 11, SH110X_WHITE);
  display.drawLine(x + 4, y + 9, x + 4, y + 15, SH110X_WHITE);
  display.drawLine(x + 5, y + 8, x + 5, y + 13, SH110X_WHITE);
  display.drawPixel(x + 5, y + 15, SH110X_WHITE);
  display.drawLine(x + 6, y + 7, x + 6, y + 12, SH110X_WHITE);
  display.drawLine(x + 7, y + 6, x + 7, y + 15, SH110X_WHITE);
  display.drawLine(x + 8, y + 2, x + 8, y + 12, SH110X_WHITE);
  display.drawPixel(x + 8, y + 15, SH110X_WHITE);
  display.drawLine(x + 9, y + 1, x + 9, y + 10, SH110X_WHITE);
  display.drawLine(x + 10, y + 1, x + 10, y + 9, SH110X_WHITE);
  display.drawLine(x + 11, y + 1, x + 11, y + 5, SH110X_WHITE);
  display.drawPixel(x + 11, y + 8, SH110X_WHITE);
  display.drawLine(x + 12, y + 1, x + 12, y + 5, SH110X_WHITE);
  display.drawPixel(x + 12, y + 9, SH110X_WHITE);
  display.drawLine(x + 13, y + 2, x + 13, y + 4, SH110X_WHITE);
  display.drawLine(x + 14, y + 2, x + 14, y + 4, SH110X_WHITE);

  if (!jumping) {
    if (runFrame < 4) {
      display.drawLine(x + 4, y + 15, x + 2, y + 18, SH110X_WHITE);
      display.drawLine(x + 7, y + 15, x + 9, y + 17, SH110X_WHITE);
    } else {
      display.drawLine(x + 4, y + 15, x + 2, y + 17, SH110X_WHITE);
      display.drawLine(x + 7, y + 15, x + 9, y + 18, SH110X_WHITE);
    }
  } else {
    display.drawLine(x + 4, y + 15, x + 3, y + 17, SH110X_WHITE);
    display.drawLine(x + 7, y + 15, x + 8, y + 17, SH110X_WHITE);
  }
}

void drawCactus(int x, int y) {
  display.drawLine(x + 4, y + 5, x + 4, y + 8, SH110X_WHITE);
  display.drawLine(x + 5, y + 7, x + 5, y + 9, SH110X_WHITE);
  display.drawLine(x + 6, y + 8, x + 6, y + 9, SH110X_WHITE);
  display.drawLine(x + 7, y + 2, x + 7, y + 15, SH110X_WHITE);
  display.drawLine(x + 8, y + 3, x + 8, y + 15, SH110X_WHITE);
  display.drawLine(x + 9, y + 10, x + 9, y + 12, SH110X_WHITE);
  display.drawLine(x + 10, y + 4, x + 10, y + 12, SH110X_WHITE);
  display.drawLine(x + 11, y + 3, x + 11, y + 11, SH110X_WHITE);
}

void drawGround(int y, int scroll) {
  display.drawFastHLine(0, y, 128, SH110X_WHITE);
  for (int i = 0; i < 128; i += 6) {
    int gx = (i - (scroll % 6) + 128) % 128;
    display.drawPixel(gx, y + 2, SH110X_WHITE);
    if (i % 12 == 0) display.drawPixel(gx + 2, y + 3, SH110X_WHITE);
  }
}

// ---- Game ----
enum GameState { STATE_START, STATE_PLAYING, STATE_GAMEOVER };
GameState state = STATE_START;

const int GROUND_Y = 52;
const int DINO_X = 12;
const int DINO_H = 18;
float dinoY = GROUND_Y - DINO_H;
float dinoVY = 0;
const float GRAVITY = 0.42;
const float JUMP_FORCE = -6.2;
bool isJumping = false;
int runFrame = 0;
int groundScroll = 0;

#define MAX_OBS 3
struct Obstacle {
  float x;
  bool active;
} obs[MAX_OBS];

float gameSpeed = 2.4;
int score = 0;
int highScore = 0;
unsigned long lastFrame = 0;
const int FRAME_MS = 33;
float cloudX[2] = {40, 100};

void resetObstacles() {
  for (int i = 0; i < MAX_OBS; i++) {
    obs[i].active = false;
    obs[i].x = 140 + i * 50;
  }
  obs[0].active = true;
}

void startGame() {
  state = STATE_PLAYING;
  dinoY = GROUND_Y - DINO_H;
  dinoVY = 0;
  isJumping = false;
  gameSpeed = 2.4;
  score = 0;
  groundScroll = 0;
  resetObstacles();
  soundStart();
}

bool buttonPressed(int pin) {
  static unsigned long lastDebounce[2] = {0, 0};
  int idx = (pin == BTN_JUMP) ? 0 : 1;
  if (digitalRead(pin) == LOW) {
    if (millis() - lastDebounce[idx] > 160) {
      lastDebounce[idx] = millis();
      return true;
    }
  }
  return false;
}

void jump() {
  if (!isJumping && state == STATE_PLAYING) {
    dinoVY = JUMP_FORCE;
    isJumping = true;
    soundJump();
  }
}

void updateGame() {
  dinoVY += GRAVITY;
  dinoY += dinoVY;
  if (dinoY >= GROUND_Y - DINO_H) {
    dinoY = GROUND_Y - DINO_H;
    dinoVY = 0;
    isJumping = false;
  }

  groundScroll += (int)gameSpeed;
  if (!isJumping) runFrame = (runFrame + 1) % 8;

  for (int i = 0; i < 2; i++) {
    cloudX[i] -= 0.35;
    if (cloudX[i] < -15) cloudX[i] = 130 + random(10, 50);
  }

  for (int i = 0; i < MAX_OBS; i++) {
    if (!obs[i].active) continue;
    obs[i].x -= gameSpeed;

    if (obs[i].x < -15) {
      float maxX = 128;
      for (int j = 0; j < MAX_OBS; j++)
        if (obs[j].active && obs[j].x > maxX) maxX = obs[j].x;
      obs[i].x = maxX + 40 + random(25, 70);
      score++;
      if (score % 5 == 0) soundScore();
    }

    int cx = (int)obs[i].x;
    int cy = GROUND_Y - 16;
    if (DINO_X + 3 < cx + 12 && DINO_X + 14 > cx + 2 &&
        (int)dinoY + 4 < cy + 16 && (int)dinoY + DINO_H > cy + 2) {
      state = STATE_GAMEOVER;
      if (score > highScore) highScore = score;
      soundGameOver();
    }
  }

  if (score >= 5 && !obs[1].active) obs[1].active = true;
  if (score >= 12 && !obs[2].active) obs[2].active = true;
  if (gameSpeed < 5.2) gameSpeed += 0.0012;
}

void drawCloud(int x, int y) {
  display.fillCircle(x, y, 2, SH110X_WHITE);
  display.fillCircle(x + 3, y - 1, 3, SH110X_WHITE);
  display.fillCircle(x + 6, y, 2, SH110X_WHITE);
}

void drawUI() {
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(2, 2);
  display.print("HI:");
  display.print(highScore);
  display.setCursor(90, 2);
  display.print(score);
}

void drawStartScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(30, 8);
  display.print("DINO RUN");
  display.setCursor(18, 22);
  display.print("Press JUMP");
  drawDino(56, 32, false, 0);
  drawGround(GROUND_Y, 0);
  display.display();
}

void drawGameOverOverlay() {
  display.fillRect(18, 14, 92, 28, SH110X_BLACK);
  display.drawRect(18, 14, 92, 28, SH110X_WHITE);
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(30, 18);
  display.print("GAME OVER");
  display.setCursor(28, 30);
  display.print("Score: ");
  display.print(score);
}

void drawPlay() {
  display.clearDisplay();
  drawGround(GROUND_Y, groundScroll);
  for (int i = 0; i < 2; i++) drawCloud((int)cloudX[i], 10 + i * 6);
  for (int i = 0; i < MAX_OBS; i++) {
    if (obs[i].active) drawCactus((int)obs[i].x, GROUND_Y - 16);
  }
  drawDino(DINO_X, (int)dinoY, isJumping, runFrame);
  drawUI();
  if (state == STATE_GAMEOVER) drawGameOverOverlay();
  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_JUMP, INPUT_PULLUP);
  pinMode(BTN_RESTART, INPUT_PULLUP);

  ledcSetup(BUZZ_CH, 2000, 8);
  ledcAttachPin(BUZZER_PIN, BUZZ_CH);
  ledcWriteTone(BUZZ_CH, 0);

  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(0x3C, true)) {
    Serial.println("SH1106 I2C failed!");
    for (;;);
  }

  display.setContrast(255);
  display.clearDisplay();
  display.display();
  randomSeed(analogRead(0) + millis());
  Serial.println("Dino game I2C ready");
}

void loop() {
  if (buttonPressed(BTN_JUMP)) {
    if (state == STATE_START || state == STATE_GAMEOVER) startGame();
    else jump();
  }
  if (buttonPressed(BTN_RESTART) && state == STATE_GAMEOVER) startGame();

  if (Serial.available()) {
    char c = Serial.read();
    if (c == ' ' || c == 'j' || c == 'J') {
      if (state == STATE_START || state == STATE_GAMEOVER) startGame();
      else jump();
    }
  }

  unsigned long now = millis();
  if (now - lastFrame < FRAME_MS) return;
  lastFrame = now;

  if (state == STATE_START) {
    drawStartScreen();
  } else {
    if (state == STATE_PLAYING) updateGame();
    drawPlay();
  }
}
