#pragma once
#include <stdint.h>

// Private Waveshare native port metadata following the allocated wire buffer.
// The public RAITH kernel context and RGB565 byte stream are unchanged.
namespace RaithPixels {
struct WireDelta {
    uint32_t width,height,force_full;
    uint32_t x0,y0,x1,y1; // half-open, zero x1/y1 means no change.
};
static_assert(sizeof(WireDelta)==28,"wire delta layout");
inline __attribute__((always_inline)) WireDelta* wire_delta(uint8_t* dst,uint32_t count){
    return reinterpret_cast<WireDelta*>(dst+count*2);
}
inline __attribute__((always_inline)) void full_delta(WireDelta& d){
    d.x0=0;d.y0=0;d.x1=d.width;d.y1=d.height;
}
// Keep the previous wire data as the exact previous frame. Compare and
// convert native RGB565 pairs once, without a second framebuffer snapshot.
// Width is always even on this port, and both buffers are word-aligned.
inline __attribute__((always_inline)) void update_delta(uint8_t* dst,const uint16_t* src,WireDelta& d){
    typedef uint32_t alias_word __attribute__((may_alias));
    auto* out=reinterpret_cast<alias_word*>(dst);
    const auto* in=reinterpret_cast<const alias_word*>(src);
    const uint32_t pairs=d.width/2;
    uint32_t x0=d.width,y0=d.height,x1=0,y1=0;
    for(uint32_t y=0;y<d.height;++y){
        uint32_t first=pairs,last=0;
        for(uint32_t x=0;x<pairs;++x){
            const uint32_t pair=*in++;
            const uint32_t swapped=((pair&0x00ff00ffu)<<8)|((pair&0xff00ff00u)>>8);
            if(*out!=swapped){
                *out=swapped;
                if(x<first)first=x;
                last=x+1;
            }
            ++out;
        }
        if(last){
            if(first*2<x0)x0=first*2;
            if(last*2>x1)x1=last*2;
            if(y<y0)y0=y;
            y1=y+1;
        }
    }
    d.x0=x1?x0:0;d.y0=y1?y0:0;d.x1=x1;d.y1=y1;
}
}
