#pragma once
#include <Arduino.h>
#include <new>
#include "waveshare_amoled_18.h"
#include "Bootloader.h"
#include "target/esp32s3/bootloader.h"
#include "raith_kernel.h"
#include "raith_wire_delta.h"
#include "waveshare_raith_image.h"

namespace waveshare18 {
constexpr uint32_t slot=2048,slot_size=1024;
static_assert(sizeof(waveshare_raith_image)<=slot_size,"RAITH image overflow");
class Runtime {
public:
    uint16_t* artwork=nullptr;
    uint8_t* wire=nullptr;
    Runtime()=default;
    Runtime(const Runtime&)=delete;
    Runtime& operator=(const Runtime&)=delete;
    ~Runtime(){if(artwork)heap_caps_free(artwork);if(wire)heap_caps_free(wire);}
    bool allocate(){
        if(artwork||wire)return artwork&&wire;
        constexpr auto caps=MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT;
        artwork=static_cast<uint16_t*>(heap_caps_calloc(pixels,2,caps));
        wire=static_cast<uint8_t*>(heap_caps_malloc(bytes+sizeof(RaithPixels::WireDelta),caps));
        if(wire)new(wire+bytes) RaithPixels::WireDelta{W,H,1,0,0,0,0};
        return artwork&&wire;
    }
    RaithPixels::WireDelta& delta(){return *RaithPixels::wire_delta(wire,pixels);}
    void prepare_frame(int rotation,bool force_full){
        auto& d=delta();
        d.width=width(rotation);d.height=height(rotation);d.force_full=force_full?1u:0u;
    }
    bool boot(void* user,int32_t(*render)(void*,uint16_t*,uint32_t,uint32_t),
              int32_t(*present)(void*,const uint8_t*,uint32_t,uint32_t),int32_t& result){
        if(!artwork||!wire)return false;
        RaithKernelContext ctx{1,W,H,wire,bytes,artwork,pixels,user,render,present};
        Esp32S3Bootloader loader(&ctx);
        if(loader.capacity()<slot+slot_size)return false;
        for(unsigned i=0;i<sizeof(waveshare_raith_image);++i){
            uint8_t old=0;
            if(!loader.read(slot+i,&old))return false;
            if(old!=waveshare_raith_image[i]&&!loader.write(slot+i,waveshare_raith_image[i]))return false;
            if(!loader.read(slot+i,&old)||old!=waveshare_raith_image[i])return false;
            if(i%16==15)delay(1);
        }
        // Real ATUM loader: validates native header+payload CRC and executes
        // the pinned independently compiled RAITH kernel from executable RAM.
        return loader.boot(slot,&result);
    }
};
}
