#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <wchar.h>
#include "draw.h"

enum { W=WIDTH*2, TOP=56, BOTTOM=TOP+HEIGHT*2, H=BOTTOM+102 };
static Game game;
static unsigned clock_tick;
static int status;
static HFONT heading, normal;
static HDC back;
static HBITMAP image, old_image;

static void rect(HDC dc,int x,int y,int w,int h,COLORREF color) {
    RECT area={x,y,x+w,y+h};
    SetDCBrushColor(dc,color);
    FillRect(dc,&area,(HBRUSH)GetStockObject(DC_BRUSH));
}

static void label(HDC dc,int x,int y,HFONT font,COLORREF color,const wchar_t *s) {
    SelectObject(dc,font);
    SetTextColor(dc,color);
    TextOutW(dc,x,y,s,(int)wcslen(s));
}

static void draw(HDC dc) {
    static const wchar_t *const hints[]={
        L"Соберите кристаллы и войдите в маяк. Оранжевые плиты одноразовые.",
        L"Здесь вода. Выберите соседнюю площадку.",
        L"Мост закрыт. Дождитесь смены фазы на прочной площадке.",
        L"Сначала соберите все кристаллы.",
        L"Нельзя ждать на мосту или треснувшей плите.",
        L"Ошибка программы. Нажмите R, чтобы начать заново."
    };
    const Machine *m=&game.now;
    const COLORREF gold=RGB(255,209,111), white=RGB(255,241,219);
    const COLORREF phase=m->r[TIDE]?RGB(255,129,156):RGB(96,235,222);
    wchar_t text[150];
    rect(dc,0,0,W,H,RGB(20,32,57));
    SetBkMode(dc,TRANSPARENT);
    label(dc,18,3,heading,white,L"КРУТЕЦКИЙ");
    label(dc,18,26,heading,white,L"МИСТИЧЕСКИЙ МАЯК");
    swprintf(text,150,L"%02u / %02u",game.level+1,level_count);
    label(dc,246,18,normal,gold,text);
    label(dc,341,18,normal,phase,m->r[TIDE]?L"= Розовые":L"− Бирюзовые");
    swprintf(text,150,L"Кристаллы %u/%u   Ходы %u",m->r[TOTAL]-m->r[LEFT_GEMS],m->r[TOTAL],m->r[TURNS]);
    label(dc,484,18,normal,white,text);

    BITMAPINFO info={0};
    info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth=WIDTH;
    info.bmiHeader.biHeight=-HEIGHT;
    info.bmiHeader.biPlanes=1;
    info.bmiHeader.biBitCount=32;
    info.bmiHeader.biCompression=BI_RGB;
    StretchDIBits(dc,0,TOP,W,HEIGHT*2,0,0,WIDTH,HEIGHT,paint(m,clock_tick),
                  &info,DIB_RGB_COLORS,SRCCOPY);
    const wchar_t *message=hints[status];
    if (m->r[WON]) message=game.level+1==level_count?
        L"Последний маяк зажжён! Enter — вернуться к первому острову.":
        L"Маяк зажжён! Нажмите Enter или щёлкните по полю для продолжения.";
    label(dc,17,BOTTOM+10,normal,m->r[WON]?gold:white,message);
    label(dc,17,BOTTOM+43,normal,RGB(177,198,226),L"Ход — WASD или стрелки    1–0 — карта");
    label(dc,17,BOTTOM+69,normal,RGB(177,198,226),L"Щелчок по соседней клетке — шаг");
    const wchar_t *buttons[]={L"Ждать",L"Z  Назад",L"R  Заново"};
    for (int i=0;i<3;i++) {
        int x=393+122*i;
        rect(dc,x,BOTTOM+43,111,43,i==0?gold:RGB(47,68,103));
        label(dc,x+(i==0?28:17),BOTTOM+53,normal,i==0?RGB(41,36,55):white,buttons[i]);
    }
}

static void command(unsigned key) {
    status=MOVED;
    if (key=='Z'||key==VK_BACK) undo(&game);
    else if (key=='R') start(&game,game.level);
    else if (key>='0' && key<='9') start(&game,(key-'0'+9)%10);
    else if (game.now.r[WON]) {
        if (key==VK_RETURN) start(&game,(game.level+1)%level_count);
    } else {
        unsigned a=0;
        switch(key) {
        case VK_UP: case 'W': a=UP; break;
        case VK_RIGHT: case 'D': a=RIGHT; break;
        case VK_DOWN: case 'S': a=DOWN; break;
        case VK_LEFT: case 'A': a=LEFT; break;
        case VK_SPACE: a=WAIT; break;
        }
        if (a) status=play(&game,a);
    }
}

static LRESULT CALLBACK events(HWND window,UINT msg,WPARAM wp,LPARAM lp) {
    switch(msg) {
    case WM_CREATE: {
        HDC screen=GetDC(window);
        back=CreateCompatibleDC(screen);
        image=CreateCompatibleBitmap(screen,W,H);
        old_image=(HBITMAP)SelectObject(back,image);
        ReleaseDC(window,screen);
        heading=CreateFontW(-19,0,0,0,800,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
        normal=CreateFontW(-17,0,0,0,600,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
        SetTimer(window,1,85,NULL);
        return 0;
    }
    case WM_TIMER:
        ++clock_tick;
        InvalidateRect(window,NULL,FALSE);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc=BeginPaint(window,&ps);
        draw(back);
        BitBlt(dc,0,0,W,H,back,0,0,SRCCOPY);
        EndPaint(window,&ps);
        return 0;
    }
    case WM_LBUTTONDOWN: {
        int x=GET_X_LPARAM(lp), y=GET_Y_LPARAM(lp);
        if (y>=TOP && y<BOTTOM) {
            if (game.now.r[WON]) command(VK_RETURN);
            else {
                int a=aim(&game.now,x/2,(y-TOP)/2);
                if (a) status=play(&game,(unsigned)a);
            }
        } else if (y>=BOTTOM+43 && y<BOTTOM+86 && x>=393 && x<759 && (x-393)%122<111) {
            int i=(x-393)/122;
            command(i==0?VK_SPACE:i==1?'Z':'R');
        }
        InvalidateRect(window,NULL,FALSE);
        return 0;
    }
    case WM_KEYDOWN:
        if (wp==VK_ESCAPE) DestroyWindow(window);
        else { command((unsigned)wp); InvalidateRect(window,NULL,FALSE); }
        return 0;
    case WM_DESTROY:
        KillTimer(window,1);
        SelectObject(back,old_image);
        DeleteObject(image);
        DeleteDC(back);
        DeleteObject(normal);
        DeleteObject(heading);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window,msg,wp,lp);
}

int WINAPI WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR args,int visible) {
    (void)prev; (void)args;
    if (!start(&game,0)) return 1;
    WNDCLASSW cls={0};
    cls.hInstance=inst;
    cls.lpszClassName=L"KrutetskiyMisticheskiyMayak";
    cls.lpfnWndProc=events;
    cls.hCursor=LoadCursorW(NULL,MAKEINTRESOURCEW(32512));
    if (!RegisterClassW(&cls)) return 1;
    RECT bounds={0,0,W,H};
    DWORD style=WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
    AdjustWindowRect(&bounds,style,FALSE);
    HWND window=CreateWindowW(cls.lpszClassName,L"Крутецкий мистический маяк",style,
        CW_USEDEFAULT,CW_USEDEFAULT,bounds.right-bounds.left,bounds.bottom-bounds.top,
        NULL,NULL,inst,NULL);
    if (!window) return 1;
    ShowWindow(window,visible);
    MSG msg;
    while(GetMessageW(&msg,NULL,0,0)>0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}
