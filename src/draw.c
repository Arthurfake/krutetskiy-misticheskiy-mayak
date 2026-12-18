#include "draw.h"

static uint32_t pixels[WIDTH * HEIGHT];
typedef uint32_t Color;

static void box(int x, int y, int w, int h, Color c) {
    int r=x+w, b=y+h;
    if (r>WIDTH) r=WIDTH;
    if (b>HEIGHT) b=HEIGHT;
    if (x<0) x=0;
    if (y<0) y=0;
    for (int j=y; j<b; ++j)
        for (int i=x; i<r; ++i) pixels[j*WIDTH+i]=c;
}

static Color blend(Color a,Color b,int amount) {
    Color out=0;
    for (unsigned shift=0; shift<24; shift+=8) {
        int x=(a>>shift)&255, y=(b>>shift)&255;
        out |= (Color)(x+(y-x)*amount/256)<<shift;
    }
    return out;
}

static unsigned noise(unsigned n) {
    n ^= n >> 16; n *= 0x7feb352du;
    n ^= n >> 15; n *= 0x846ca68bu;
    return n ^ (n >> 16);
}

static void star(int x,int y,Color c) {
    box(x-2,y,5,1,c);
    box(x,y-2,1,5,c);
}

static void sky(unsigned f) {
    const Color skybands[] = {0x363367,0x71487e,0xbb5c83,0xf78a77,0xffbd80};
    for (int y=0; y<52; ++y) {
        int b=y/13;
        box(0,y,WIDTH,1,blend(skybands[b],skybands[b+1],(y%13)*20));
    }
    for (unsigned i=1; i<=48; ++i) {
        unsigned n=noise(i);
        int x=n%WIDTH, y=(n>>12)%30;
        if (((f/9+i)%12)==0) star(x,y,0xffdfb8);
        else box(x,y,1,1,0xb7a3d8);
    }
    /* A striped sun and low ribbons of cloud. */
    for (int y=9; y<52; ++y) {
        int w=0;
        while ((w+1)*(w+1)+(y-37)*(y-37)<=28*28) ++w;
        if (y==32 || y==38 || y==44 || y==45 || y==49 || y==50) continue;
        box(270-w,y,2*w+1,1,blend(0xfff8b1,0xffad6a,(y-9)*5));
    }
    for (unsigned i=0; i<12; ++i) {
        unsigned n=noise(i+91);
        int x=(int)((n+f/10)%450)-52, y=12+(int)((n>>8)%30);
        Color c=y<24?0x9b5b89:0xe37c89;
        box(x,y,29,1,c); box(x+6,y-2,13,2,c);
        box(x+14,y-3,9,3,c); box(x+32,y,7,1,c);
    }
    for (int x=0; x<WIDTH; ++x) {
        int a=x%84; if (a>42) a=84-a;
        int b=(x+17)%64; if (b>32) b=64-b;
        int h=(a*3+b*2)/10 + (int)(noise(x/3)%3);
        if (x>226 && x<320) h/=3;
        box(x,52-h,1,h,0x815077);
        box(x,53-b/4,1,b/4,0x503b66);
    }
    /* Distant radio masts, cables and a small flock of birds. */
    for (int i=0; i<3; ++i) {
        int x=38+18*i, h=22-i*4;
        box(x,49-h,2,h,0x453359); box(x-3,53-h,8,1,0x453359);
        box(x,47-h,2,2,((f/9)%2)?0xffc686:0xe57272);
        for (int j=0; j<18; ++j) box(x+j,53-h+j*(24-j)/24,1,1,0x533961);
    }
    for (int i=0; i<5; ++i) {
        int x=172+9*i, y=21+(i-2)*(i-2)*2+i;
        box(x-3,y,2,1,0x473156); box(x-1,y+1,3,1,0x473156);
        box(x+2,y,2,1,0x473156);
    }
}

static void ocean(unsigned f) {
    for (int y=52; y<HEIGHT; ++y) {
        Color c=y<89 ? blend(0x714273,0x223861,(y-52)*7) :
                       blend(0x223861,0x101d39,(y-89)*256/151);
        box(0,y,WIDTH,1,c);
    }
    for (unsigned i=0; i<680; ++i) {
        unsigned n=noise(i+543);
        int y=53+(int)((n>>10)%181), x=(int)((n+f/(2+i%4))%404)-12;
        Color c=pixels[y*WIDTH];
        box(x,y,2+(int)((n>>19)%11),1,blend(c,0x6da7bb,i%7?23:57));
    }
    for (unsigned i=0; i<106; ++i) {
        unsigned n=noise(i+336+f/4);
        int y=52+(int)(n%97);
        int w=5+(int)((n>>6)%31);
        int x=270+(int)((n>>11)%56)-28-w/2;
        box(x,y,w,1,blend(0xffb779,0x263967,(y-52)*256/97));
    }
    for (int side=0; side<2; ++side) {
        for (int i=0; i<52; ++i) {
            int h=(52-i)*(52-i)/126+(int)(noise(i/3+side*13)%6);
            int x=side?WIDTH-1-i:i;
            box(x,61-h,1,h,0x2d284e);
            box(x,60-h,1,2,0x644060);
            box(x,61,1,h/3,0x493860);
        }
    }
    for (int i=0; i<17; ++i) {
        unsigned n=noise(i+403);
        int x=n%WIDTH, y=69+(n>>11)%163;
        if ((i+f/6)%8==0) star(x,y,0x96bee0);
    }
}

static void quay(int x,int y,int i,int cracked) {
    Color top=cracked?0xc88054:0x397588, rim=cracked?0xffbd68:0x79b9bd;
    box(x-15,y-8,31,24,0x0d1b32);
    box(x-13,y-10,27,28,0x0d1b32);
    box(x-14,y+3,29,12,cracked?0x773c45:0x244762);
    box(x-13,y+10,27,2,cracked?0xa64d3e:0x2e5b72);
    for (int k=-10; k<=11; k+=7) box(x+k,y+11,2,4,0x162e49);
    box(x-14,y-8,29,17,rim); box(x-12,y-10,25,21,rim);
    box(x-13,y-7,27,15,top); box(x-11,y-8,23,17,top);
    box(x-11,y+8,23,2,cracked?0x9d543b:0x30546a);
    if (cracked) {
        for (int k=-11; k<12; k+=6) box(x+k,y-8,3,2,0x673849);
        box(x-3,y-6,3,5,0x623244); box(x-3,y-2,7,3,0x623244);
        box(x+1,y+1,3,3,0x623244); box(x-2,y+4,4,3,0x623244);
        box(x+4,y-4,4,2,0xffd379);
    } else {
        for (int k=0;k<5;++k) {
            unsigned n=noise(i*9+k);
            box(x-10+n%19,y-5+(n>>7)%12,2+(n>>16)%3,1,k%2?0x5593a0:0x32677a);
        }
        box(x-11,y-6,2,2,0x94c5bb); box(x+10,y+5,2,2,0x24475c);
    }
}

static void gate(int x,int y,int red,int open) {
    Color light=red?0xff7792:0x48f5ed;
    Color mid=red?0xbd4067:0x228d9d;
    Color base=red?0x512644:0x163f5d;
    if (open) {
        box(x-15,y-10,31,24,0x101a34);
        box(x-14,y-9,29,21,mid);
        box(x-14,y-9,29,18,light);
        box(x-12,y-7,25,14,base);
        for(int j=-10;j<11;j+=4) box(x+j,y-6,2,12,mid);
        box(x-10,y+11,21,2,light);
    } else {
        for(int j=-13;j<=12;j+=5) {
            box(x+j,y-9,3,1,mid); box(x+j,y+9,3,1,mid);
        }
        for (int j=-8;j<9;j+=5) {
            box(x-14,y+j,2,3,light); box(x+13,y+j,2,3,light);
        }
        box(x-9,y-5,19,11,base);
    }
    Color c=open?0xfff9d5:light;
    if (red) {
        box(x-6,y-3,13,2,c); box(x-6,y+2,13,2,c);
    } else box(x-6,y-1,13,3,c);
}

static void gem(int x,int y,unsigned f) {
    box(x-6,y+3,13,3,0x24495b);
    y-=6+(int)((f/5)%3);
    for(int j=-8;j<=8;++j) {
        int d=j<0?-j:j, w=6-d*3/4;
        box(x-w-1,y+j,2*w+3,1,0x814634);
        box(x-w,y+j,2*w+1,1,0xffce42);
        box(x-w,y+j,w+1,1,j<0?0xffffa4:0xffe05e);
        if(j>0) box(x+1,y+j,w,1,0xf38539);
    }
    box(x-2,y-5,2,5,0xffffff);
    if ((f/5)%4==0) star(x+8,y-7,0xfff7bf);
}

static void tower(int x,int y,int on,unsigned f) {
    Color lamp=on?0xfff597:0x534363;
    if (on) {
        for (int i=0; i<23; ++i) {
            int dx=i+10, dy=i/6;
            box(x+dx,y-23-dy,1,2*dy+1,0xffd36a);
            box(x-dx,y-23-dy,1,2*dy+1,0xffd36a);
        }
    }
    box(x-11,y+1,23,5,0x12263f);
    for(int i=0;i<20;++i) {
        int w=8-i/5;
        box(x-w-1,y+2-i,2*w+3,1,0x1d2541);
        box(x-w,y+2-i,2*w+1,1,(i/5)%2?0xe95956:0xffe9ba);
        box(x+w-3,y+2-i,4,1,(i/5)%2?0xab374c:0xdb9886);
    }
    box(x-2,y-3,5,7,0x202844);
    box(x-9,y-19,19,3,0x25233d); box(x-6,y-27,13,8,0x23233e);
    box(x-4,y-25,9,6,lamp); box(x,y-25,1,6,0xb96750);
    box(x-8,y-28,17,2,0x432644); box(x-5,y-30,11,2,0xf05651);
    box(x-3,y-32,7,2,0xffac63); box(x,y-35,1,3,0x242442);
    if (on && (f/4)%2) star(x,y-23,0xffffff);
}

static void drone(int x,int y,unsigned f) {
    static const char *art[] = {
        "         yy        ",
        "         yo        ",
        "         d         ",
        "     ddddddddd     ",
        "    dwwwwwwwwwd    ",
        "   dwwwwwwwwwssd   ",
        "   dwwddddddddsd   ",
        "  dswdbbbbbbbbdwd  ",
        "  dswdbbccbbccdwd  ",
        "  dssdbbccbbccdwd  ",
        "   dssdbbbbbbdwd   ",
        "    dwwwwwwwwsd    ",
        " rrroorrrrrrrd     ",
        "  rrdswwyywwsd     ",
        "   dwswwwwwwswd    ",
        "   dssddddddssd    ",
        "    ddoyddoydd     ",
        "      y    y       "
    };
    box(x-8,y+5,17,2,0x182b48); box(x-5,y+4,11,4,0x182b48);
    y-=15+(int)((f/6)%2);
    for (unsigned j=0;j<sizeof art/sizeof *art;++j) {
        for (int i=0;art[j][i];++i) {
            Color c;
            switch(art[j][i]) {
            case 'y': c=0xffe878;break;
            case 'o': c=0xff8840;break;
            case 'r': c=0xee4059;break;
            case 's': c=0x94bad6;break;
            case 'd': c=0x14203c;break;
            case 'b': c=0x173b58;break;
            case 'c': c=0x68ffed;break;
            case 'w': c=0xfff8df;break;
            default: continue;
            }
            box(x-9+i,y+(int)j,1,1,c);
        }
    }
}

const uint32_t *paint(const Machine *m,unsigned frame) {
    sky(frame);
    ocean(frame);
    for (int i=0; i<CELLS; ++i) {
        int x=X0+(i%COLS)*DX, y=Y0+(i/COLS)*DY;
        char c=(char)m->ram[i];
        if (c=='~') continue;
        if (c=='A'||c=='B') gate(x,y,c=='B',m->r[TIDE]==(c=='B'));
        else quay(x,y,i,c=='!');
        if (c=='*') gem(x,y,frame+i);
        if (c=='E') tower(x,y,!m->r[LEFT_GEMS],frame);
        if (m->r[POS]==i && !m->r[WON]) drone(x,y,frame);
    }
    return pixels;
}

int aim(const Machine *m,int x,int y) {
    if (x<X0-DX/2 || x>=X0+COLS*DX-DX/2 || y<Y0-DY/2 || y>=Y0+ROWS*DY-DY/2)
        return 0;
    int a=(x-X0+DX/2)/DX-m->r[POS]%COLS;
    int b=(y-Y0+DY/2)/DY-m->r[POS]/COLS;
    if (!a && !b) return WAIT;
    if (!a && (b==-1 || b==1)) return b<0?UP:DOWN;
    if (!b && (a==-1 || a==1)) return a<0?LEFT:RIGHT;
    return 0;
}
