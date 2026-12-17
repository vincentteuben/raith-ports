#include <Arduino.h>
#include <Wire.h>
#include <SD_MMC.h>
#include "waveshare_raith.h"

using namespace waveshare18;
namespace {
Board panel;
Runtime runtime;
bool shown=false,accepted=false;
int32_t render(void*,uint16_t* out,uint32_t w,uint32_t h){
    if(out!=runtime.artwork||w!=W||h!=H)return -1;
    if(shown)return 0;
    constexpr uint16_t colors[]={0xf800,0x07e0,0x001f,0xffff,0};
    for(unsigned y=0;y<H;++y)for(unsigned x=0;x<W;++x)
        out[size_t(y)*W+x]=colors[x*5/W];
    return 1;
}
int32_t present(void*,const uint8_t* data,uint32_t w,uint32_t h){
    if(data!=runtime.wire||w!=W||h!=H)return -1;
    for(size_t i=0;i<pixels;++i)
        if((uint16_t(data[2*i])<<8|data[2*i+1])!=runtime.artwork[i])return -2;
    if(!panel.present(data,bytes))return -3;
    shown=true;return 0;
}
}
void setup(){
    Serial.begin(115200);
    Serial.println("RAITH | Waveshare AMOLED 1.8 V1 candidate");
    if(!panel.begin()||!runtime.allocate()){Serial.println("Panel / PSRAM FAIL");return;}
    int32_t result=-99;
    accepted=runtime.boot(nullptr,render,present,result)&&result==0&&shown;
    Serial.println(accepted?"ATUM / RAITH RGB565 scanout submitted | inspect color bars":"ATUM / RAITH FAIL");
    // No writes or automatic formatting. Unmounted is normal without card.
    if(panel.enable_sd()&&SD_MMC.setPins(2,1,3)&&SD_MMC.begin("/sdcard",true,false))
        Serial.printf("SD card mounted | %llu MiB\n",SD_MMC.cardSize()/1048576ULL);
    else Serial.println("SD card unavailable");
}
void loop(){
    Point p{};
    if(panel.touch(p)&&accepted&&Serial.availableForWrite()>64)Serial.printf("FT3168 touch %u %u\n",unsigned(p.x),unsigned(p.y));
    delay(30);
}
