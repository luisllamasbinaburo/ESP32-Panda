// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <stdint.h>
#include <memory>
#include "Config.h"
namespace demo {
class Scene {
public:
    bool begin(int width,int height);
    void update(uint32_t dt);
    void action();
    void tilt(float x,float y);
    void togglePause() { paused_=!paused_; }
    void nextTheme() { theme_=(theme_+1)%3; }
    int width() const { return w_; }
    int height() const { return h_; }
    size_t memoryBytes() const { return sizeof(*this)+W*H*2; }
    void composeRows(int y,int count,uint16_t* out,bool swap=false) const;

private:
    static constexpr int W=240,H=135;
    int w_=0,h_=0,theme_=0;
    float gx_=0,gy_=0;
    uint32_t carry_=0,tick_=0;
    bool paused_=false;
    std::unique_ptr<uint16_t[]> pixels_;
    int burst_=0;
    void draw();
    void dot(int x,int y,uint16_t color);
    void box(int x,int y,int w,int h,uint16_t color);
    void line(int x,int y,int u,int v,uint16_t color,int width=1);
    void oval(int x,int y,int rx,int ry,uint16_t color);
    void butterfly(int x,int y,float p,uint16_t color);
    void panda(float p);
};
}
