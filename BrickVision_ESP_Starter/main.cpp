#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dwmapi.h>
#include <string>
#include <vector>
#include <cmath>

#pragma comment(lib, "dwmapi.lib")

static HWND g_hwnd = nullptr;
static bool g_menu = true;
static bool g_demo = true;
static bool g_box = true, g_skeleton = true, g_health = true;
static bool g_name = true, g_distance = true, g_hat = true, g_tracers = false;
static int g_fps = 60;
static LARGE_INTEGER g_freq{}, g_last{};

struct Toggle { const wchar_t* label; bool* value; };
static Toggle toggles[] = {
    {L"2D Box ESP (demo)", &g_box},
    {L"Skeleton ESP (demo)", &g_skeleton},
    {L"Health ESP (demo)", &g_health},
    {L"Name ESP (demo)", &g_name},
    {L"Distance ESP (demo)", &g_distance},
    {L"Chinese hat (demo)", &g_hat},
    {L"Tracers (demo)", &g_tracers},
    {L"Demo target", &g_demo},
};

void Text(HDC dc, int x, int y, const wchar_t* s, COLORREF c=RGB(235,240,250), int size=15) {
    SetBkMode(dc, TRANSPARENT); SetTextColor(dc, c);
    HFONT f = CreateFontW(size,0,0,0,FW_MEDIUM,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
    auto old=(HFONT)SelectObject(dc,f); TextOutW(dc,x,y,s,(int)wcslen(s));
    SelectObject(dc,old); DeleteObject(f);
}
void Line(HDC dc,int x1,int y1,int x2,int y2,COLORREF c,int w=2) {
    HPEN p=CreatePen(PS_SOLID,w,c); auto old=(HPEN)SelectObject(dc,p);
    MoveToEx(dc,x1,y1,nullptr); LineTo(dc,x2,y2);
    SelectObject(dc,old); DeleteObject(p);
}
void Rect(HDC dc,int l,int t,int r,int b,COLORREF c,int w=2) {
    HPEN p=CreatePen(PS_SOLID,w,c); auto old=(HPEN)SelectObject(dc,p);
    auto br=(HBRUSH)GetStockObject(HOLLOW_BRUSH); auto ob=(HBRUSH)SelectObject(dc,br);
    Rectangle(dc,l,t,r,b); SelectObject(dc,ob); SelectObject(dc,old); DeleteObject(p);
}
void Filled(HDC dc,int l,int t,int r,int b,COLORREF c) {
    HBRUSH br=CreateSolidBrush(c); RECT rc{l,t,r,b}; FillRect(dc,&rc,br); DeleteObject(br);
}
void DrawDemo(HDC dc, int sw, int sh) {
    if(!g_demo) return;
    int cx=sw/2, top=sh/2-185, bottom=sh/2+185, left=cx-82, right=cx+82;
    COLORREF green=RGB(100,255,140);
    if(g_box) Rect(dc,left,top,right,bottom,green,2);
    if(g_hat) {
        POINT p[3]={{cx,top-34},{cx-32,top-4},{cx+32,top-4}};
        HPEN pen=CreatePen(PS_SOLID,2,RGB(255,210,80)); auto op=(HPEN)SelectObject(dc,pen);
        HBRUSH br=CreateSolidBrush(RGB(255,210,80)); auto ob=(HBRUSH)SelectObject(dc,br);
        Polygon(dc,p,3); SelectObject(dc,ob); SelectObject(dc,op); DeleteObject(br); DeleteObject(pen);
    }
    if(g_skeleton) {
        int headY=top+48, neckY=top+95, hipY=top+220;
        Ellipse(dc,cx-18,headY-18,cx+18,headY+18);
        Line(dc,cx,headY+18,cx,hipY,green,2);
        Line(dc,cx,neckY,cx-48,neckY+62,green,2);
        Line(dc,cx,neckY,cx+48,neckY+62,green,2);
        Line(dc,cx,hipY,cx-36,bottom-8,green,2);
        Line(dc,cx,hipY,cx+36,bottom-8,green,2);
    }
    if(g_health) {
        Filled(dc,left-12,top, left-7,bottom,RGB(55,55,55));
        Filled(dc,left-12,bottom-110,left-7,bottom,RGB(70,230,110));
    }
    if(g_name) Text(dc,left,top-24,L"DemoPlayer",green,15);
    if(g_distance) Text(dc,right+10,top+8,L"25 m",RGB(235,240,250),14);
    if(g_tracers) Line(dc,sw/2,sh-10,cx,bottom,RGB(255,90,90),1);
}
void DrawMenu(HDC dc) {
    if(!g_menu) return;
    int x=28,y=28,w=310,h=390;
    Filled(dc,x,y,x+w,y+h,RGB(22,25,32));
    Rect(dc,x,y,x+w,y+h,RGB(75,90,110),1);
    Filled(dc,x+1,y+1,x+w-1,y+42,RGB(34,40,52));
    Text(dc,x+16,y+12,L"BRICKVISION  |  ESP 1.0",RGB(120,210,255),17);
    Text(dc,x+16,y+54,L"VISUALS  —  DEMO OVERLAY",RGB(155,170,190),12);
    int yy=y+82;
    for(auto &t:toggles) {
        Filled(dc,x+17,yy+1,x+31,yy+15,*t.value?RGB(80,210,130):RGB(65,70,80));
        Rect(dc,x+17,yy+1,x+31,yy+15,RGB(130,145,160),1);
        Text(dc,x+42,yy,L"%s",RGB(235,240,250),14);
        // Draw the label directly (TextOut does not format strings).
        Text(dc,x+42,yy,t.label,RGB(235,240,250),14);
        yy+=34;
    }
    Text(dc,x+16,y+h-48,L"INSERT: menu    END: exit",RGB(150,165,185),12);
    Text(dc,x+16,y+h-28,L"F12: toggle demo target",RGB(150,165,185),12);
}
LRESULT CALLBACK WndProc(HWND h,UINT m,WPARAM wp,LPARAM lp) {
    switch(m) {
    case WM_HOTKEY:
        if(wp==1) { g_menu=!g_menu; InvalidateRect(h,nullptr,FALSE); }
        if(wp==2) { g_demo=!g_demo; InvalidateRect(h,nullptr,FALSE); }
        return 0;
    case WM_KEYDOWN:
        if(wp==VK_END) { PostQuitMessage(0); return 0; }
        if(wp==VK_INSERT) { g_menu=!g_menu; return 0; }
        if(wp==VK_F12) { g_demo=!g_demo; return 0; }
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps; HDC dc=BeginPaint(h,&ps);
        RECT rc; GetClientRect(h,&rc);
        HDC mem=CreateCompatibleDC(dc); HBITMAP bmp=CreateCompatibleBitmap(dc,rc.right,rc.bottom);
        auto old=(HBITMAP)SelectObject(mem,bmp);
        // Transparent color-key background.
        Filled(mem,0,0,rc.right,rc.bottom,RGB(1,0,1));
        DrawDemo(mem,rc.right,rc.bottom); DrawMenu(mem);
        BitBlt(dc,0,0,rc.right,rc.bottom,mem,0,0,SRCCOPY);
        SelectObject(mem,old); DeleteObject(bmp); DeleteDC(mem);
        EndPaint(h,&ps); return 0;
    }
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h,m,wp,lp);
}
int WINAPI wWinMain(HINSTANCE inst,HINSTANCE, PWSTR,int) {
    QueryPerformanceFrequency(&g_freq);
    WNDCLASSEXW wc{sizeof(wc)}; wc.lpfnWndProc=WndProc; wc.hInstance=inst;
    wc.lpszClassName=L"BrickVisionOverlay"; wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
    RegisterClassExW(&wc);
    int sw=GetSystemMetrics(SM_CXSCREEN), sh=GetSystemMetrics(SM_CYSCREEN);
    g_hwnd=CreateWindowExW(WS_EX_TOPMOST|WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_TOOLWINDOW,
        wc.lpszClassName,L"BrickVision ESP",WS_POPUP,0,0,sw,sh,nullptr,nullptr,inst,nullptr);
    SetLayeredWindowAttributes(g_hwnd,RGB(1,0,1),0,LWA_COLORKEY);
    MARGINS margins{-1}; DwmExtendFrameIntoClientArea(g_hwnd,&margins);
    ShowWindow(g_hwnd,SW_SHOW);
    RegisterHotKey(g_hwnd,1,0,VK_INSERT);
    RegisterHotKey(g_hwnd,2,0,VK_F12);
    // 60 Hz render/update target. This starter draws a demo mannequin, not live game entities.
    LARGE_INTEGER now; QueryPerformanceCounter(&now); g_last=now;
    MSG msg{};
    while(msg.message!=WM_QUIT) {
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
        QueryPerformanceCounter(&now);
        double elapsed=double(now.QuadPart-g_last.QuadPart)/g_freq.QuadPart;
        if(elapsed >= 1.0/60.0) { InvalidateRect(g_hwnd,nullptr,FALSE); g_last=now; }
        Sleep(1);
    }
    UnregisterHotKey(g_hwnd,1); UnregisterHotKey(g_hwnd,2);
    return 0;
}
