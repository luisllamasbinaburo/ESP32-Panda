// SPDX-License-Identifier: Apache-2.0
#define NOMINMAX
#include <windows.h>
#include "Scene.h"
#include <cstdint>

namespace {
demo::Scene game;
uint16_t pixels[240*135];
uint32_t image[240*135];
DWORD last;
bool key(int k) { return (GetAsyncKeyState(k)&0x8000)!=0; }
LRESULT CALLBACK events(HWND window,UINT message,WPARAM wp,LPARAM lp) {
    switch (message) {
        case WM_TIMER: {
            DWORD now=GetTickCount(),dt=now-last;
            last=now;
            if (GetForegroundWindow()!=window) return 0;
            game.tilt(float(key(VK_RIGHT)-key(VK_LEFT)),float(key(VK_DOWN)-key(VK_UP)));
            game.update(dt);
            InvalidateRect(window,nullptr,FALSE);
            return 0;
        }
        case WM_PAINT: {
            PAINTSTRUCT paint;
            HDC dc=BeginPaint(window,&paint);
            game.composeRows(0,135,pixels);
            for (int i=0;i<240*135;i++) {
                unsigned c=pixels[i];
                image[i]=((c>>11)*255/31<<16)|(((c>>5)&63)*255/63<<8)|((c&31)*255/31);
            }
            BITMAPINFO info{};
            info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
            info.bmiHeader.biWidth=240;
            info.bmiHeader.biHeight=-135;
            info.bmiHeader.biPlanes=1;
            info.bmiHeader.biBitCount=32;
            RECT r;
            GetClientRect(window,&r);
            StretchDIBits(dc,0,0,r.right,r.bottom,0,0,240,135,image,&info,DIB_RGB_COLORS,SRCCOPY);
            EndPaint(window,&paint);
            return 0;
        }
        case WM_KEYDOWN:
            if (lp & (1L<<30)) return 0;
            if (wp==VK_SPACE) game.togglePause();
            if (wp=='Z') game.action();
            if (wp=='X') game.nextTheme();
            if (wp==VK_ESCAPE) DestroyWindow(window);
            return 0;
        case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcA(window,message,wp,lp);
}
}
int WINAPI WinMain(HINSTANCE instance,HINSTANCE,LPSTR,int show) {
    if (!game.begin(240,135)) return 1;
    WNDCLASSA wc{};
    wc.lpfnWndProc=events;
    wc.hInstance=instance;
    wc.lpszClassName="Panda";
    wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
    if (!RegisterClassA(&wc)) return 1;
    RECT rect={0,0,960,540};
    DWORD style=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
    AdjustWindowRect(&rect,style,FALSE);
    HWND window=CreateWindowA(wc.lpszClassName,"PANDA   |   Z: butterflies    X: palette    Arrows: tilt    Space: pause",
        style,CW_USEDEFAULT,CW_USEDEFAULT,rect.right-rect.left,rect.bottom-rect.top,
        nullptr,nullptr,instance,nullptr);
    if (!window) return 1;
    ShowWindow(window,show);
    last=GetTickCount();
    if (!SetTimer(window,1,16,nullptr)) return 1;
    MSG msg;
    while (GetMessage(&msg,nullptr,0,0)>0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
