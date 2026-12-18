#include "game.h"
#include "rom.h"

static int run(Machine *m) {
    return execute(m, rom, sizeof rom, 2048) == VM_OK;
}

int load_map(Machine *m, const char *map) {
    unsigned spawn = 0, exit_count = 0;
    for (unsigned i = 0; i < REGISTERS; ++i) m->r[i] = 0;
    for (unsigned i = 0; i < RAM_SIZE; ++i) m->ram[i] = 0;
    for (unsigned i = 0; i < CELLS; ++i) {
        char c = map[i];
        switch (c) {
        case 'S': ++spawn; break;
        case 'E': ++exit_count; break;
        case '~': case '.': case 'A': case 'B': case '*': case '!': break;
        default: return 0;
        }
        m->ram[i] = (uint8_t)c;
    }
    return !map[CELLS] && spawn == 1 && exit_count == 1 && run(m);
}

int start(Game *g, unsigned level) {
    Machine m;
    if (level >= level_count || !load_map(&m, maps[level])) return 0;
    g->now = m;
    g->next = g->available = 0;
    g->level = level;
    return 1;
}

int step(Machine *m, unsigned action) {
    if (action < UP || action > WAIT || m->r[WON]) return WATER;
    Machine copy = *m;
    copy.r[PORT_INPUT] = (uint16_t)action;
    if (!run(&copy)) return FAULT;
    if (copy.r[REPORT] == MOVED) *m = copy;
    return copy.r[REPORT];
}

int play(Game *g, unsigned action) {
    Machine before = g->now;
    int result = step(&g->now, action);
    if (result == MOVED) {
        g->undo[g->next] = before;
        g->next = (g->next + 1) % HISTORY;
        if (g->available < HISTORY) ++g->available;
    }
    return result;
}

int undo(Game *g) {
    if (!g->available) return 0;
    g->next = (g->next + HISTORY - 1) % HISTORY;
    g->now = g->undo[g->next];
    --g->available;
    return 1;
}
