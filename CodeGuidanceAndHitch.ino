#include <Mouse.h>

const uint8_t BTN_PIN   = 2;  // normaler Taster gegen GND
const uint8_t RELAY_PIN = 5;  // Relaiskontakt NO gegen GND

const unsigned long DEBOUNCE_MS = 30;
const unsigned long COOLDOWN_MS = 400;

// Erster Klickpunkt ab rechter unterer Ecke
const int OFFSET_LEFT_PX = 20;
const int OFFSET_UP_PX   = 25;

// Zweiter Klickpunkt: gleiche Höhe, ca. 4 cm weiter links
// Am Tablet praktisch anpassen
const int RELAY_EXTRA_LEFT_PX = 90;

struct InputState {
  bool lastRaw;
  bool stable;
  unsigned long lastChange;
  unsigned long lastFire;
};

InputState btnState   = { HIGH, HIGH, 0, 0 };
InputState relayState = { HIGH, HIGH, 0, 0 };

void forceBottomRightEdge() {
  for (int i = 0; i < 40; i++) {
    Mouse.move(127, 127, 0);
    delay(2);
  }
}

void moveMouseRelative(int x, int y) {
  while (x != 0 || y != 0) {
    int moveX = constrain(x, -127, 127);
    int moveY = constrain(y, -127, 127);

    Mouse.move(moveX, moveY, 0);

    x -= moveX;
    y -= moveY;

    delay(2);
  }
}

void leftClick() {
  Mouse.press(MOUSE_LEFT);
  delay(25);
  Mouse.release(MOUSE_LEFT);
}

void clickAtOffset(int leftPx, int upPx) {
  forceBottomRightEdge();
  delay(5);

  moveMouseRelative(-leftPx, -upPx);
  delay(5);

  leftClick();
}

bool checkInput(InputState &state, bool raw, bool activeState) {
  if (raw != state.lastRaw) {
    state.lastChange = millis();
    state.lastRaw = raw;
  }

  if (millis() - state.lastChange > DEBOUNCE_MS) {
    if (state.stable != raw) {
      state.stable = raw;

      if (state.stable == activeState) {
        if (millis() - state.lastFire > COOLDOWN_MS) {
          state.lastFire = millis();
          return true;
        }
      }
    }
  }

  return false;
}

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(RELAY_PIN, INPUT_PULLUP);

  Mouse.begin();
}

void loop() {
  bool btnRaw = digitalRead(BTN_PIN);
  bool relayRaw = digitalRead(RELAY_PIN);

  // Taster Pin 2: erster Klickpunkt
  if (checkInput(btnState, btnRaw, LOW)) {
    clickAtOffset(OFFSET_LEFT_PX, OFFSET_UP_PX);
  }

  // Relais Pin 5: zweiter Klickpunkt, 4 cm weiter links
  if (checkInput(relayState, relayRaw, LOW)) {
    clickAtOffset(OFFSET_LEFT_PX + RELAY_EXTRA_LEFT_PX, OFFSET_UP_PX);
  }
}