#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "failure at %d: %s\n", __LINE__, #x); exit(1); } } while (0)

static const char *const routes[] = {
    "RRRDDRRRRUUUULLRRDDR",
    "RRRUWUUULLWLLLLDDDDRRRUU",
    "RRWUURRDDRRWRDDUURRUU",
    "RRRUULLLLLLDDRRRDD",
    "UUULLWDDDRRRRWRUUURRDDDLLDDLLRRD",
    "LLLDDRLUUUURRRRRRRDD",
    "RRUUDDWDDRDDRRUWUURRUUURDDDDD",
    "UURRRDDLLLLLLRRRDD",
    "DDDWDDDRRRRRWRUUURRRUUULLLLLLDDDRR",
    "DDDLLLUUUUUURRWRRRRRRRDDLDDRWDDUUU",
};

static void campaign(void) {
    Game g;
    const char *keys = "URDLW";
    CHECK(level_count == sizeof routes / sizeof routes[0]);
    for (unsigned l=0; l<level_count; ++l) {
        CHECK(start(&g,l));
        Machine initial = g.now;
        for (const char *s = routes[l]; *s; ++s) {
            const char *k = strchr(keys,*s);
            CHECK(k && !g.now.r[WON]);
            CHECK(play(&g,(unsigned)(k-keys)+1) == MOVED);
        }
        CHECK(g.now.r[WON] && !g.now.r[LEFT_GEMS]);
        CHECK(g.now.r[TURNS] == strlen(routes[l]));
        CHECK(play(&g, WAIT) != MOVED);
        while (undo(&g)) {}
        CHECK(!memcmp(&initial,&g.now,sizeof initial));
    }
    CHECK(!start(&g,level_count));
    CHECK(!load_map(&g.now,"SE"));
    CHECK(start(&g,0));
    for (int i=0; i<HISTORY+13; ++i) CHECK(play(&g,WAIT) == MOVED);
    for (int i=0; i<HISTORY; ++i) CHECK(undo(&g));
    CHECK(!undo(&g) && g.now.r[TURNS] == 13);
    puts("Campaign: all routes, terminal state and undo ring OK");
}

/* Separate coordinate model, used only in tests. It never interprets ROM. */
typedef struct {
    char board[CELLS+1];
    int x, y, left, turns, win;
} Model;

static Model reset(unsigned level) {
    Model s = {0};
    strcpy(s.board,maps[level]);
    for (int i=0; i<CELLS; ++i) {
        if (s.board[i] == '*') ++s.left;
        if (s.board[i] == 'S') {
            s.x = i%COLS; s.y = i/COLS;
            s.board[i] = '.';
        }
    }
    return s;
}

static int predict(Model *s, unsigned action) {
    int x = s->x + (action == RIGHT) - (action == LEFT);
    int y = s->y + (action == DOWN) - (action == UP);
    if (x<0 || y<0 || x>=COLS || y>=ROWS) return WATER;
    char *next = &s->board[y*COLS+x], *old = &s->board[s->y*COLS+s->x];
    if (action == WAIT && *old != '.') return UNSAFE;
    if (*next == '~') return WATER;
    if (*next == ((s->turns%2) ? 'A' : 'B')) return GATE;
    if (*next == 'E' && s->left) return LOCKED;
    if (*next == '*') { *next = '.'; --s->left; }
    if (*old == '!') *old = '~';
    s->x = x; s->y = y; ++s->turns;
    s->win = *next == 'E';
    return MOVED;
}

static uint32_t seed = 0x1842ac73u;
static unsigned random_action(void) {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return 1 + seed%5;
}

int main(void) {
    campaign();
    Game g;
    unsigned coverage[5] = {0};
    for (unsigned i=0; i<1000; ++i) {
        unsigned level=i%level_count;
        Model s = reset(level);
        CHECK(start(&g,level));
        CHECK(s.left == g.now.r[TOTAL]);
        for (int j=0; j<200; ++j) {
            unsigned a = random_action();
            Machine before = g.now;
            int expected = predict(&s,a);
            CHECK(play(&g,a) == expected);
            ++coverage[expected];
            if (expected != MOVED) CHECK(!memcmp(&before,&g.now,sizeof before));
            CHECK(!memcmp(g.now.ram,s.board,CELLS));
            CHECK(g.now.r[POS] == s.y*COLS+s.x);
            CHECK(g.now.r[TIDE] == (s.turns&1));
            CHECK(g.now.r[LEFT_GEMS] == s.left);
            CHECK(g.now.r[TURNS] == s.turns && g.now.r[WON] == s.win);
            if (s.win) { CHECK(start(&g,level)); s = reset(level); }
        }
    }
    for (int i=0; i<5; ++i) CHECK(coverage[i]);
    puts("Model: 200000 deterministic transitions, all outcomes covered");
    return 0;
}
