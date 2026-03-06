#include <Adafruit_Protomatter.h>
#include "digital_726pt7b.h"

// ================= PANEL CONFIG =================
constexpr uint8_t rgbPins[]  = {40, 42, 41, 37, 38, 39};
constexpr uint8_t addrPins[] = {45, 36, 48, 35, 21};
constexpr uint8_t clockPin = 2;
constexpr uint8_t latchPin = 47;
constexpr uint8_t oePin    = 14;

constexpr uint16_t PANEL_WIDTH  = 128;
constexpr uint16_t PANEL_HEIGHT = 32;
constexpr uint16_t HALF_WIDTH   = PANEL_WIDTH / 2;

constexpr unsigned long DEBOUNCE_DELAY = 50; // ms

// ================= DISPLAY =================
Adafruit_Protomatter matrix(
  PANEL_WIDTH, 4, 1,
  (uint8_t*)rgbPins,
  5, (uint8_t*)addrPins,
  clockPin, latchPin, oePin, false
);

// ================= BUTTON PINS =================
constexpr uint8_t BUTTON_HOME_INCREASE = 3; // A1
constexpr uint8_t BUTTON_HOME_RESET    = 9; // A2
constexpr uint8_t BUTTON_AWAY_INCREASE = 10; // A3
constexpr uint8_t BUTTON_AWAY_RESET    = 11; // A4

// =================================================
// DEBOUNCED BUTTON
// =================================================
struct DebouncedButton {
  uint8_t pin;
  bool lastStableState;
  bool lastReading;
  unsigned long lastChangeTime;

  DebouncedButton(uint8_t p)
    : pin(p),
      lastStableState(HIGH),
      lastReading(HIGH),
      lastChangeTime(0) {}

  void begin() {
    pinMode(pin, INPUT_PULLUP);
  }

  bool pressed() {
    bool reading = digitalRead(pin);

    if (reading != lastReading) {
      lastChangeTime = millis();
      lastReading = reading;
    }

    if ((millis() - lastChangeTime) > DEBOUNCE_DELAY) {
      if (reading != lastStableState) {
        lastStableState = reading;

        if (lastStableState == LOW) { // active LOW
          return true;
        }
      }
    }

    return false;
  }
};

// =================================================
// SCORE STRUCT
// =================================================
struct Score {
  uint8_t value;
  DebouncedButton btnIncrease;
  DebouncedButton btnReset;
  uint16_t color;
  uint8_t xOffset;
  bool changed;
};

// =================================================
// SCORES
// =================================================
Score homeScore {
  0,
  { BUTTON_HOME_INCREASE },
  { BUTTON_HOME_RESET },
  matrix.color565(0, 255, 0),
  0,
  true
};

Score awayScore {
  0,
  { BUTTON_AWAY_INCREASE },
  { BUTTON_AWAY_RESET },
  matrix.color565(255, 0, 0),
  HALF_WIDTH,
  true
};

// =================================================

void setup() {
  initMatrix();
  initButtons();

  displayScore(homeScore);
  displayScore(awayScore);
}

// =================================================

void loop() {

  updateScore(homeScore);
  updateScore(awayScore);

  if (homeScore.changed)  displayScore(homeScore);
  if (awayScore.changed)  displayScore(awayScore);
}

// =================================================
// INITIALIZATION
// =================================================

void initButtons() {
  homeScore.btnIncrease.begin();
  homeScore.btnReset.begin();
  awayScore.btnIncrease.begin();
  awayScore.btnReset.begin();
}

void initMatrix() {
  ProtomatterStatus status = matrix.begin();
  if (status != PROTOMATTER_OK) while (true);

  matrix.setFont(&digital_726pt7b);
  matrix.setTextWrap(false);
  matrix.setTextSize(1);
}

// =================================================
// SCORE LOGIC
// =================================================

void updateScore(Score &score) {

  score.changed = false;

  if (score.btnIncrease.pressed()) {
    score.value++;
    score.changed = true;
  }

  if (score.btnReset.pressed()) {
    score.value = 0;
    score.changed = true;
  }
}

// =================================================
// DISPLAY
// =================================================

void displayScore(const Score &score) {

  matrix.fillRect(score.xOffset, 0, HALF_WIDTH, PANEL_HEIGHT, 0);

  matrix.setTextColor(score.color);
  drawCenteredNumber(score.value, score.xOffset);

  matrix.show();
}

// =================================================

void drawCenteredNumber(uint8_t number, uint8_t xOffset) {

  char buffer[4];
  sprintf(buffer, "%u", number);

  int16_t x1, y1;
  uint16_t w, h;

  matrix.getTextBounds(buffer, 0, 0, &x1, &y1, &w, &h);

  int x = xOffset + (HALF_WIDTH - w) / 2 - x1;
  int y = (PANEL_HEIGHT - h) / 2 - y1;

  matrix.setCursor(x, y);
  matrix.print(buffer);
}
