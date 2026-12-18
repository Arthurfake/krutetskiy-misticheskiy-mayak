#define _POSIX_C_SOURCE 200809L
#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

static struct termios original;
static int interactive;

static void restore(void) {
    if (interactive) {
        tcsetattr(STDIN_FILENO,TCSANOW,&original);
        fputs("\033[0m\033[?25h\n",stdout);
    }
}

static void setup(void) {
    if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO)) return;
    if (tcgetattr(STDIN_FILENO,&original) != 0) return;
    struct termios raw=original;
    raw.c_lflag &= ~(ICANON|ECHO|ISIG);
    raw.c_cc[VMIN]=1;
    raw.c_cc[VTIME]=0;
    if (tcsetattr(STDIN_FILENO,TCSANOW,&raw)==0) {
        interactive=1;
        atexit(restore);
        fputs("\033[2J\033[?25l",stdout);
    }
}

static void tile(char c,int phase) {
    const char *ink="37", *icon=" . ";
    switch (c) {
    case '~': ink="34"; icon=" ~ "; break;
    case '@': ink="97"; icon="[@]"; break;
    case '!': ink="33"; icon="[!]"; break;
    case 'E': ink="92"; icon="[E]"; break;
    case '*': ink="93"; icon=" * "; break;
    case 'A': ink="96"; icon=phase?" a ":"[A]"; break;
    case 'B': ink="95"; icon=phase?"[B]":" b "; break;
    }
    if (interactive) printf("\033[%sm%s\033[0m",ink,icon);
    else fputs(icon,stdout);
}

static void show(const Game *g,int status) {
    static const char *const msg[]={
        "Collect all crystals, then enter E.", "Water. Choose another tile.",
        "Bridge closed. Wait on solid ground.", "Crystals still missing.",
        "You can only wait on solid ground.", "ROM error."
    };
    const Machine *m=&g->now;
    if (interactive) fputs("\033[H",stdout);
    printf(" КРУТЕЦКИЙ МИСТИЧЕСКИЙ МАЯК\n Island %02u/%02u   %c   %u/%u gems   %5u turns\n",
           g->level+1,level_count,m->r[TIDE]?'B':'A',
           m->r[TOTAL]-m->r[LEFT_GEMS],m->r[TOTAL],m->r[TURNS]);
    for (int i=0;i<CELLS;++i) {
        if (i%COLS==0) fputs("        ",stdout);
        tile(i==m->r[POS]?'@':(char)m->ram[i],m->r[TIDE]);
        if (i%COLS==COLS-1) putchar('\n');
    }
    puts("\n @ drone   * crystal   ! fragile   E beacon");
    puts(" [A]/[B] open bridge   a/b closed bridge");
    puts(" WASD move   SPACE wait   Z undo   R reset");
    puts(" 1..9/0 choose island   Q quit");
    const char *hint=g->now.r[WON] ? (g->level+1==level_count?
        "Final beacon lit! Enter to play again." : "Beacon lit! Enter for the next island.") : msg[status];
    printf(" %-52s\n",hint);
    fflush(stdout);
}

int main(void) {
    Game g;
    if (!start(&g,0)) return 1;
    setup();
    int status=MOVED;
    for (;;) {
        show(&g,status);
        int c=getchar();
        if (c==EOF || c==3 || c=='q' || c=='Q') break;
        if (c>='A' && c<='Z') c+='a'-'A';
        status=MOVED;
        if (c=='z') undo(&g);
        else if (c=='r') start(&g,g.level);
        else if (c>='0' && c<='9') start(&g,(unsigned)(c-'0'+9)%10);
        else if (g.now.r[WON]) {
            if (c=='\n' || c=='\r') start(&g,(g.level+1)%level_count);
        } else {
            unsigned action=c=='w'?UP:c=='d'?RIGHT:c=='s'?DOWN:c=='a'?LEFT:c==' '?WAIT:0;
            if (action) status=play(&g,action);
        }
    }
    return 0;
}
