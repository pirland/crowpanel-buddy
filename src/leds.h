#pragma once
#include <Adafruit_NeoPixel.h>

// CrowPanel: 5 RGB LEDs on GPIO 48
#define PIXEL_PIN   48
#define PIXEL_COUNT 5

static Adafruit_NeoPixel _pixels(PIXEL_COUNT, PIXEL_PIN, NEO_GRB + NEO_KHZ800);

inline void ledsInit() {
  _pixels.begin();
  _pixels.clear();
  _pixels.show();
}

inline void ledsSet(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < PIXEL_COUNT; i++)
    _pixels.setPixelColor(i, r, g, b);
  _pixels.show();
}

inline void ledsOff() {
  _pixels.clear();
  _pixels.show();
}
