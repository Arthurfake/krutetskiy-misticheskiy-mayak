#ifndef BEACON_DRAW_H
#define BEACON_DRAW_H
#include "game.h"

enum { WIDTH=384, HEIGHT=240, X0=32, Y0=74, DX=32, DY=24 };
/* Packed 0x00RRGGBB pixels, top left origin. Time is purely cosmetic. */
const uint32_t *paint(const Machine *m, unsigned frame);
int aim(const Machine *m, int x, int y);
#endif
