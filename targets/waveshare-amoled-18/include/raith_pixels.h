#pragma once
#include <stdint.h>
#include "raith_wire_delta.h"

// Target-local specialization of the shared RAITH wire-order contract.
// The real upstream flat kernel includes this header for this port only.
// Native little-endian RGB565 pairs are swapped in a single aligned word;
// unaligned/tail pixels retain the canonical byte-wise implementation.
namespace RaithPixels {
inline __attribute__((always_inline)) void write_full_span(uint8_t* dst,const uint16_t* src,uint32_t count){
    uint32_t i=0;
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    if(((reinterpret_cast<uintptr_t>(dst)|reinterpret_cast<uintptr_t>(src))&3u)==0){
        typedef uint32_t alias_word __attribute__((may_alias));
        auto* out=reinterpret_cast<alias_word*>(dst);
        const auto* in=reinterpret_cast<const alias_word*>(src);
        for(;i+1<count;i+=2){
            const uint32_t pair=in[i/2];
            out[i/2]=((pair&0x00ff00ffu)<<8)|((pair&0xff00ff00u)>>8);
        }
    }
#endif
    for(;i<count;++i){
        const uint16_t c=src[i];
        dst[i*2]=uint8_t(c>>8);
        dst[i*2+1]=uint8_t(c);
    }
}

inline __attribute__((always_inline)) void write_span(uint8_t* dst,const uint16_t* src,uint32_t count){
#if defined(RAITH_WAVESHARE_FUSED_DELTA)
    // Only the pinned port kernel receives this flag; the runtime owns an
    // aligned wire buffer with the private metadata tail. Both logical
    // orientations have an even width and exactly 164864 pixels.
    WireDelta& d=*wire_delta(dst,count);
    if(!d.force_full){
        update_delta(dst,src,d);
        return;
    }
    typedef uint32_t alias_word __attribute__((may_alias));
    auto* out=reinterpret_cast<alias_word*>(dst);
    const auto* in=reinterpret_cast<const alias_word*>(src);
    for(uint32_t i=0;i<count/2;++i){
        const uint32_t pair=in[i];
        out[i]=((pair&0x00ff00ffu)<<8)|((pair&0xff00ff00u)>>8);
    }
    full_delta(d);
#else
    write_full_span(dst,src,count);
#endif
}
}
