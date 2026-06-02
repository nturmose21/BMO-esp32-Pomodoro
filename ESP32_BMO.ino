#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Fonts/FreeSansBold9pt7b.h>
#include "bitmaps.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define SDA_PIN 8
#define SCL_PIN 9
#define OLED_ADDR 0x3C

#define BTN1_PIN 3
#define BTN2_PIN 4

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Animation
const uint32_t FRAME_TIME_US = 1000000UL / 60;
uint32_t lastFrameTime = 0;
uint16_t currentFrame = 0;

// Pomodoro
bool pomoVisible = true;
bool timerRunning = false;
bool breakMode = false;

uint32_t workMinutes = 30;
const uint32_t breakMinutes = 5;

uint32_t timerEndMillis = 0;
uint32_t remainingSeconds = 30 * 60;

// Button tracking
bool lastBtn1 = HIGH;
bool lastBtn2 = HIGH;
uint32_t btn1PressTime = 0;
uint32_t btn2PressTime = 0;
bool btn1Held = false;
bool btn2Held = false;

const uint32_t HOLD_TIME = 1000;

void startTimer(uint32_t minutes, bool isBreak) {
  breakMode = isBreak;
  timerRunning = true;
  remainingSeconds = minutes * 60;
  timerEndMillis = millis() + remainingSeconds * 1000UL;
}

void stopTimer() {
  timerRunning = false;
  breakMode = false;
  remainingSeconds = workMinutes * 60;
}

void updateTimer() {
  if (!timerRunning) {
    remainingSeconds = workMinutes * 60;
    return;
  }

  int32_t timeLeft = (int32_t)(timerEndMillis - millis()) / 1000;

  if (timeLeft <= 0) {
    if (!breakMode) {
      startTimer(breakMinutes, true);
    } else {
      stopTimer();
    }
  } else {
    remainingSeconds = timeLeft;
  }
}
void printCenteredText(const char* text, int y) {
  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);

  int x = (SCREEN_WIDTH - w) / 2 - x1;

  display.setCursor(x, y);
  display.print(text);
}

void printCenteredDefault(const char* text, int y) {
  int textWidth = strlen(text) * 6; // default font = 6px per char
  int x = (SCREEN_WIDTH - textWidth) / 2;

  display.setCursor(x, y);
  display.print(text);
}

void drawPomodoroOverlay() {
  if (!pomoVisible) return;

  uint16_t mins = remainingSeconds / 60;
  uint16_t secs = remainingSeconds % 60;

  char timeText[6];
  sprintf(timeText, "%02d:%02d", mins, secs);

  bool settingMode = !timerRunning;
  bool blinkOn = (millis() / 500) % 2 == 0;

  display.setTextWrap(false);

  // ===== TIME =====
  display.setFont(&FreeSansBold9pt7b);
  display.setTextColor(SSD1306_BLACK);

  if (!settingMode || blinkOn) {
    printCenteredText(timeText, 17);
  }

  // ===== MODE TEXT =====
  display.setFont(NULL); // default small font
  display.setTextSize(1);
  display.setTextColor(SSD1306_BLACK);

  if (timerRunning) {
    if (breakMode) {
      printCenteredDefault("BREAK", 22);
    } else {
      printCenteredDefault("WORK", 22);
    }
  } else {
    printCenteredDefault("READY", 22);
  }

  display.display();
}
void handleButtons() {
  bool btn1 = digitalRead(BTN1_PIN);
  bool btn2 = digitalRead(BTN2_PIN);

  // Button 1
  if (lastBtn1 == HIGH && btn1 == LOW) {
    btn1PressTime = millis();
    btn1Held = false;
  }

  if (btn1 == LOW && !btn1Held && millis() - btn1PressTime > HOLD_TIME) {
    btn1Held = true;

    if (!timerRunning) {
      startTimer(workMinutes, false);
    } else {
      stopTimer();
    }
  }

  if (lastBtn1 == LOW && btn1 == HIGH) {
    if (!btn1Held && !timerRunning) {
      workMinutes += 5;
      if (workMinutes > 120) workMinutes = 120;
    }
  }

  // Button 2
  if (lastBtn2 == HIGH && btn2 == LOW) {
    btn2PressTime = millis();
    btn2Held = false;
  }

  if (btn2 == LOW && !btn2Held && millis() - btn2PressTime > HOLD_TIME) {
    btn2Held = true;

    if (!timerRunning) {
      if (workMinutes > 5) workMinutes -= 5;
    }
  }

  if (lastBtn2 == LOW && btn2 == HIGH) {
    if (!btn2Held) {
      pomoVisible = !pomoVisible;
    }
  }

  lastBtn1 = btn1;
  lastBtn2 = btn2;
}

void setup() {
  pinMode(BTN1_PIN, INPUT_PULLUP);
  pinMode(BTN2_PIN, INPUT_PULLUP);

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(1000000);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    while (true);
  }

  display.clearDisplay();
  display.display();

  remainingSeconds = workMinutes * 60;
}

void loop() {
  handleButtons();
  updateTimer();

  uint32_t now = micros();

  if (now - lastFrameTime >= FRAME_TIME_US) {
    lastFrameTime += FRAME_TIME_US;

    display.clearDisplay();

    display.drawBitmap(
      0,
      0,
      epd_bitmap_allArray[currentFrame],
      128,
      64,
      SSD1306_WHITE
    );

    drawPomodoroOverlay();

    display.display();

    currentFrame++;
    if (currentFrame >= epd_bitmap_allArray_LEN) {
      currentFrame = 0;
    }
  }
}