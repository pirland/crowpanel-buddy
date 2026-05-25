#pragma once
#include <Arduino.h>

// CrowPanel rotary encoder: CLK=45, DT=42, SW=41 (all active-low with pull-ups)
#define ENC_CLK 45
#define ENC_DT  42
#define ENC_SW  41

static volatile int8_t _encPending = 0;

void IRAM_ATTR _encISR() {
  bool clk = digitalRead(ENC_CLK);
  bool dt  = digitalRead(ENC_DT);
  _encPending += (clk != dt) ? 1 : -1;
}

struct InputState {
  int8_t encDelta;   // net encoder clicks since last poll (+CW / -CCW)
  bool   swShort;    // short press released (< 600ms)
  bool   swLong;     // long press fired (>= 600ms hold)
};

static uint32_t _swPressedAt = 0;
static bool     _swLongFired = false;
static bool     _swPrev      = false;

inline void inputInit() {
  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT,  INPUT_PULLUP);
  pinMode(ENC_SW,  INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENC_CLK), _encISR, CHANGE);
}

inline InputState inputPoll() {
  InputState s = {0, false, false};

  noInterrupts();
  s.encDelta  = _encPending;
  _encPending = 0;
  interrupts();

  bool cur = (digitalRead(ENC_SW) == LOW);
  uint32_t now = millis();

  if (cur && !_swPrev) {
    _swPressedAt = now;
    _swLongFired = false;
  }
  if (cur && !_swLongFired && (now - _swPressedAt) >= 600) {
    _swLongFired = true;
    s.swLong = true;
  }
  if (!cur && _swPrev && !_swLongFired) {
    s.swShort = true;
  }
  _swPrev = cur;
  return s;
}
