#include "draw.h"

/* Standalone wasm32 has no C library. Struct copies may lower to these calls. */
void *memcpy(void *dst, const void *src, size_t n) {
    unsigned char *d=dst;
    const unsigned char *s=src;
    for (size_t i=0; i<n; ++i) d[i]=s[i];
    return dst;
}
void *memset(void *dst, int value, size_t n) {
    unsigned char *d=dst;
    for (size_t i=0; i<n; ++i) d[i]=(unsigned char)value;
    return dst;
}

static Game game;
#define API(name) __attribute__((export_name(#name)))

API(begin) int begin(unsigned n) { return start(&game,n); }
API(count) unsigned count(void) { return level_count; }
API(input) int input(unsigned key) { return play(&game,key); }
API(rewindTurn) int rewind_turn(void) { return undo(&game); }
API(depth) unsigned depth(void) { return game.available; }
API(readPort) unsigned read_port(unsigned i) {
    return i<REGISTERS ? game.now.r[i] : 0;
}
API(pointer) int pointer(int x,int y) { return aim(&game.now,x,y); }
API(frame) const uint32_t *frame(unsigned clock) { return paint(&game.now,clock); }
