#pragma once
#include <stdint.h>

struct Palette {
  uint16_t body, bg, text, textDim, ink;
};

bool characterInit(const char* name);
bool characterLoaded();

// 0..6: sleep, idle, busy, attention, celebrate, dizzy, heart.
void characterSetState(uint8_t state);

void characterTick();
void characterInvalidate();
void characterClose();

// Peek mode renders the GIF at half scale in the upper info-panel strip.
void characterSetPeek(bool peek);

const Palette& characterPalette();
