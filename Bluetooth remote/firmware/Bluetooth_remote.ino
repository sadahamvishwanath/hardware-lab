#include <BleKeyboard.h>

const int BTN_MUTE = 5;
const int BTN_BACK = 4;
const int BTN_PLAY = 3;
const int BTN_FWD  = 2;

BleKeyboard bleKeyboard("VLC Remote 2", "Sadaham", 100);  // new name = Windows can't reuse the old bond

const int PINS[] = {BTN_MUTE, BTN_BACK, BTN_PLAY, BTN_FWD};
bool lastState[4] = {HIGH, HIGH, HIGH, HIGH};
uint32_t lastPress[4] = {0, 0, 0, 0};

void action(int pin) {
  if (!bleKeyboard.isConnected()) return;

  if (pin == BTN_PLAY) {
    bleKeyboard.write(KEY_MEDIA_PLAY_PAUSE);
  } else if (pin == BTN_MUTE) {
    bleKeyboard.write(KEY_MEDIA_MUTE);
  } else if (pin == BTN_BACK) {
    bleKeyboard.press(KEY_LEFT_ALT);
    bleKeyboard.press(KEY_LEFT_ARROW);
    delay(20);
    bleKeyboard.releaseAll();
  } else if (pin == BTN_FWD) {
    bleKeyboard.press(KEY_LEFT_ALT);
    bleKeyboard.press(KEY_RIGHT_ARROW);
    delay(20);
    bleKeyboard.releaseAll();
  }
}

void setup() {
  Serial.begin(115200);
  for (int p : PINS) pinMode(p, INPUT_PULLUP);
  bleKeyboard.begin();
}

void loop() {
  for (int i = 0; i < 4; i++) {
    bool s = digitalRead(PINS[i]);
    if (s == LOW && lastState[i] == HIGH && millis() - lastPress[i] > 50) {
      lastPress[i] = millis();
      action(PINS[i]);
    }
    lastState[i] = s;
  }
}