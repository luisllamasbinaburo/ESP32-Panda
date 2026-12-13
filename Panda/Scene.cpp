// SPDX-License-Identifier: Apache-2.0
#include "Scene.h"
#include <algorithm>
#include <cmath>
#include <new>

namespace demo {
namespace {
constexpr float tau=6.283185307f;
int sat(int n) { return std::max(0,std::min(255,n)); }
uint16_t rgb(int r,int g,int b) {
    return uint16_t((sat(r)>>3)<<11 | (sat(g)>>2)<<5 | (sat(b)>>3));
}
uint16_t blend(uint16_t a,uint16_t b,int t) {
    t=sat(t);
    int s=256-t;
    return uint16_t((((a&0xf800)*s+(b&0xf800)*t)>>8 & 0xf800) |
                    (((a&31)*s+(b&31)*t)>>8 & 31) |
                    (((a&0x07e0)*s+(b&0x07e0)*t)>>8 & 0x07e0));
}
const uint16_t ink=rgb(12,7,26),gold=rgb(255,188,55);
const uint16_t red=rgb(227,35,69),wine=rgb(147,19,58),ice=rgb(166,213,248),white=0xffff;
}
bool Scene::begin(int w,int h) {
    if (w<160 || w>480 || h<90 || h>270) return false;
    pixels_.reset(new(std::nothrow) uint16_t[W*H]);
    if (!pixels_) return false;
    w_=w; h_=h; carry_=tick_=0; gx_=gy_=0; paused_=false; theme_=burst_=0;
    draw();
    return true;
}
void Scene::tilt(float x,float y) {
    if (paused_) return;
    gx_=std::max(-1.f,std::min(1.f,x*config::TiltGain));
    gy_=std::max(-1.f,std::min(1.f,y*config::TiltGain));
}
void Scene::action() { if (!paused_) burst_=112; }
void Scene::update(uint32_t dt) {
    if (!paused_) {
        // A full cycle clears any manual burst.
        if (dt>=8000) burst_=0;
        carry_+=dt%8000;
        while (carry_>=25) {
            carry_-=25;
            tick_=(tick_+1)%320;
            if (burst_) --burst_;
        }
    }
    if (pixels_) draw();
}
void Scene::composeRows(int y,int count,uint16_t* out,bool swap) const {
    if (!out || !pixels_ || y<0 || y>=h_ || count<1 || count>h_-y) return;
    for (int j=y;j<y+count;j++) {
        const auto* row=pixels_.get()+(j*H/h_)*W;
        for (int i=0;i<w_;i++) {
            uint16_t c=row[i*W/w_];
            *out++=swap?uint16_t((c<<8)|(c>>8)):c;
        }
    }
}
void Scene::dot(int x,int y,uint16_t c) {
    if (unsigned(x)<W && unsigned(y)<H) pixels_[y*W+x]=c;
}
void Scene::box(int x,int y,int w,int h,uint16_t c) {
    int a=std::max(0,x),b=std::min(W+0,x+w);
    if (a>=b) return;
    for (int j=std::max(0,y);j<std::min(H+0,y+h);j++)
        std::fill(pixels_.get()+j*W+a,pixels_.get()+j*W+b,c);
}
void Scene::line(int x,int y,int u,int v,uint16_t c,int width) {
    int n=std::max(1,std::max(std::abs(x-u),std::abs(y-v)));
    for (int i=0;i<=n;i++) box(x+(u-x)*i/n-width/2,y+(v-y)*i/n-width/2,width,width,c);
}
void Scene::oval(int x,int y,int rx,int ry,uint16_t c) {
    for (int j=-ry;j<=ry;j++) {
        int r=int(rx*std::sqrt(1.f-float(j*j)/(ry*ry))+.4f);
        box(x-r,y+j,2*r+1,1,c);
    }
}

void Scene::butterfly(int x,int y,float p,uint16_t color) {
    int w=3+int(4*(.5f+.5f*std::cos(p)));
    for (int d:{-1,1}) {
        oval(x+d*w,y-3,w,6,ink);
        oval(x+d*w,y-3,w-1,5,color);
        oval(x+d*(w-1),y+3,w-1,4,blend(color,wine,65));
        dot(x+d*w,y-5,white);
        line(x,y-4,x+d*3,y-8,ink);
    }
    oval(x,y,1,5,ink);
}
void Scene::panda(float p) {
    const uint16_t coat=rgb(35,32,55),cream=rgb(255,249,228),pink=rgb(255,155,163);
    const uint16_t leaf=rgb(88,163,43),rim=rgb(191,224,69);
    float chew=.5f-.5f*std::cos(12*p);
    float bite=std::fmod(tick_/80.f,1.f);
    int x=120+int(3*std::sin(p*2)),y=55+int(3*chew);
    oval(120,119,57,9,rgb(68,139,92));
    oval(120,90,40,33,coat); oval(120,96,33,26,cream);
    for (int d:{-1,1}) {
        oval(120+d*32,110,15,14,coat);
        oval(120+d*32,113,7,5,rgb(120,83,100));
        for (int i=-1;i<=1;i++) oval(120+d*32+i*5,104+i*i,2,2,pink);
        oval(x+d*30,y-23,14,14,coat);
        oval(x+d*30,y-23,8,8,rgb(104,75,92));
    }
    oval(x,y,44,33,rgb(220,204,180));
    oval(x,y-2,44,32,cream);
    for (int d:{-1,1}) {
        int u=x+d*19;
        oval(u,y-1,12,13,coat); oval(u+d*4,y+3,10,9,coat);
        if (tick_%160<7) {
            for (int j=-5;j<=5;j++) box(u+j,y-1+j*j/6,1,2,white);
        } else {
            oval(u-d*2,y,7,8,ink); oval(u-d*3,y-3,3,3,white); dot(u+d*2,y+2,white);
        }
        oval(x+d*30,y+12,7,3,pink);
        for (int j=0;j<2;j++) line(x+d*30+j*4-2,y+11,x+d*30+j*4-3,y+13,cream);
    }
    oval(x,y+6,5,3,coat);
    oval(x,y+15,7,3+int(4*chew),coat);
    oval(x,y+17+int(3*chew),4,2,pink);
    // Feed the stalk towards the mouth in three steps, then pull it back.
    float feed=bite<.82f?bite/.82f:(1-bite)/.18f;
    int length=61-int(15*feed);
    for (int i=0;i<length;i++) {
        int u=x+i,v=y+15+i/2;
        box(u,v-3,1,7,leaf);
        box(u,v-2,1,2,rim);
        if ((i+int(15*feed))%16<2) box(u,v-4,1,9,rgb(51,120,56));
    }
    for (int j=0;j<26;j++) {
        int u=x+length-8+j,v=y+15+length/2;
        int r=int(4*std::sin(tau*j/52));
        box(u,v-j/3-r,1,2*r+1,leaf);
        box(u,v+j-r-1,1,2*r+1,rim);
    }
    int paw=33-int(12*feed);
    oval(x+paw,y+19+paw/2,11,10,coat);
    oval(x+paw,y+14+paw/2,8,4,rgb(56,51,74));
    oval(x-31,y+36,12,12,coat);
    for (int i=0;i<3;i++) {
        int h=(tick_+i*9)%32;
        if (h<19) box(x-6-i*3+h/4,y+17+h,2,2,rim);
    }
}
void Scene::draw() {
    float p=tau*tick_/320;
    const uint16_t skies[]={rgb(102,202,182),rgb(255,176,154),rgb(127,158,221)};
    const uint16_t grove[]={rgb(50,149,104),rgb(156,132,78),rgb(63,123,136)};
    for (int j=0;j<H;j++) box(0,j,W,1,blend(skies[theme_],rgb(255,249,184),j*3));
    oval(174,24,16,16,rgb(255,243,174));
    for (int layer=0;layer<2;layer++) for (int k=0;k<12;k++) {
        int x=(k*41+layer*7)%246;
        if (x>58 && x<182 && layer) continue;
        int w=layer?10:5;
        auto shade=blend(grove[theme_],white,layer?0:99);
        for (int j=0;j<116;j++) {
            int u=x+(j-65)*(k%5-2)/18;
            box(u,j,w,1,shade);
            box(u+1,j,2,1,blend(shade,white,72));
            if ((j+11*k)%28<2) box(u-1,j,w+2,1,blend(shade,ink,65));
        }
    }
    for (int side:{-1,1}) for (int i=0;i<8;i++) {
        int x=120+side*(70+i*37%54),y=i*39%94;
        for (int d:{-1,1}) for (int j=0;j<23;j++) {
            int r=int(4*std::sin(tau*j/46));
            int v=y-j/2+int(.14f*j*std::sin(p+i));
            box(x+j*d,v-r,1,2*r+1,blend(grove[theme_],ink,i%3*34));
        }
    }
    oval(120,147,200,53,rgb(157,205,97));
    for (int i=0;i<35;i++) {
        int x=i*71%240,y=111+i*13%25;
        if (x>69 && x<171) continue;
        oval(x,y,5,2,grove[theme_]);
        if (i%2) {
            for (int d:{-1,1}) {
                oval(x+2*d,y-5,2,2,white); oval(x,y-5+2*d,2,2,white);
            }
            oval(x,y-5,2,2,gold);
        }
    }
    panda(p);
    for (int i=0;i<(burst_?8:3);i++) {
        float a=i<3?p*(i+1):p+burst_*.066f;
        int x=120+int((i%2?1:-1)*(76+25*std::sin(a+i*4))+gx_*15);
        int y=50+int(31*std::sin(a*2+2*i)+gy_*10);
        butterfly(x,y,p*(5+i)+i,i%3==0?gold:i%3==1?rgb(255,122,163):rgb(89,210,255));
    }
}
}
