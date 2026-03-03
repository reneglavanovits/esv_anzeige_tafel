#include <Adafruit_Protomatter.h>
#include "digital_726pt7b.h"

// ---------------- PANEL PINS ----------------
//uint8_t rgbPins[]  = {7, 8, 9, 10, 11, 12}; // g b r
uint8_t rgbPins[]  = {9, 7, 8, 12, 10, 11};
uint8_t addrPins[] = {17, 18, 19, 20, 21};
uint8_t clockPin = 14;
uint8_t latchPin = 15;
uint8_t oePin    = 16;

// ---------------- DISPLAY ----------------
Adafruit_Protomatter matrix(
  128, 4, 1, rgbPins, 5, addrPins, clockPin, latchPin, oePin, false
);

// ---------------- BUTTONS ----------------
#define BUTTON_HOME_INCREASE  23 // 23 A1
#define BUTTON_AWAY_INCREASE  24 // 24 A2
#define BUTTON_HOME_RESET 25 // 25 A3
#define BUTTON_AWAY_RESET 26 // 26 A4

// ---------------- SCORE ----------------
int home = 0;
int away = 0;

uint16_t COLOR_HOME = matrix.color565(0,255,0);
uint16_t COLOR_AWAY = matrix.color565(255,0,0);
// ------------------------------------------------

void setup() {
  pinMode(BUTTON_HOME_INCREASE, INPUT_PULLUP);
  pinMode(BUTTON_AWAY_INCREASE, INPUT_PULLUP);
  pinMode(BUTTON_HOME_RESET, INPUT_PULLUP);
  pinMode(BUTTON_AWAY_RESET, INPUT_PULLUP);

  ProtomatterStatus status = matrix.begin();
  if (status != PROTOMATTER_OK) while (1);

  matrix.setFont(&digital_726pt7b);
  matrix.setTextWrap(false);
  matrix.setTextSize(1);

  displayScore(true, true);
}

// ------------------------------------------------

void loop() {
  bool homeChanged = false;
  bool awayChanged = false;
/*
  // HOME button
  if (!digitalRead(BUTTON_HOME_INCREASE)) {
      home++;
      homeChanged = true;
  }

  // AWAY button
  if (!digitalRead(BUTTON_AWAY_INCREASE)) {
      away++;
      awayChanged = true;
  }

  // HOME-Reset button
  if (!digitalRead(BUTTON_HOME_RESET)) {
      home = 0;
      homeChanged = true;
  }

  // AWAY-Reset button
  if (!digitalRead(BUTTON_AWAY_RESET)) {
      away = 0;
      awayChanged = true;
  }

  if (homeChanged || awayChanged) displayScore(homeChanged, awayChanged); */

  updateScore(BUTTON_HOME_INCREASE, BUTTON_HOME_RESET, &home, &homeChanged);
  updateScore(BUTTON_AWAY_INCREASE, BUTTON_AWAY_RESET, &away, &awayChanged);

  if (homeChanged || awayChanged) {
    displayScore(homeChanged, awayChanged);
  }

  delay(100);
}

void updateScore(int buttonIncrease, int buttonReset, int *score, bool *changed) {
    if (!digitalRead(buttonIncrease)) {
        (*score)++;
        *changed = true;
    }
    if (!digitalRead(buttonReset)) {
        *score = 0;
        *changed = true;
    }
}

// ------------------------------------------------

void displayScore(bool homeChanged, bool awayChanged) {

   if (homeChanged) {
    matrix.fillRect(0, 0, 64, 32, 0);  // clear only HOME half
    matrix.setTextColor(COLOR_HOME);
    drawCenteredNumber(home, 0);
  }

  if (awayChanged) {
    matrix.fillRect(64, 0, 64, 32, 0); // clear only AWAY half
    matrix.setTextColor(COLOR_AWAY);
    drawCenteredNumber(away, 64);
  }

  matrix.show();
}

// ------------------------------------------------

void drawCenteredNumber(uint8_t number, int xOffset) {

  char buf[3];
  sprintf(buf, "%d", number);

  int16_t x1, y1;
  uint16_t w, h;

  matrix.getTextBounds(buf, 0, 0, &x1, &y1, &w, &h);

  int x = xOffset + (64 - w) / 2 - x1;
  int y = (32 - h) / 2 - y1;

  matrix.setCursor(x, y);
  matrix.print(buf);
}
