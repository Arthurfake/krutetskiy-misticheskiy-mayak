#ifndef BEACON_GAME_H
#define BEACON_GAME_H
#include "vm.h"

enum { COLS = 11, ROWS = 7, CELLS = COLS * ROWS, HISTORY = 256 };
enum Action { UP = 1, RIGHT, DOWN, LEFT, WAIT };
enum Port { PORT_INPUT, POS, TIDE, LEFT_GEMS, TURNS, WON, REPORT, TOTAL };
enum Report { MOVED, WATER, GATE, LOCKED, UNSAFE, FAULT };
typedef struct {
    Machine now, undo[HISTORY];
    unsigned next, available, level;
} Game;

extern const char *const maps[];
extern const unsigned level_count;

int load_map(Machine *m, const char *map);
int start(Game *g, unsigned level);
int step(Machine *m, unsigned action);
int play(Game *g, unsigned action);
int undo(Game *g);
#endif
