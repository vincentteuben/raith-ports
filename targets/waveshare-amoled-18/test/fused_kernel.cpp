#include "raith_kernel.h"
#include "raith_wire_delta.h"
#include "amoled_geometry.h"
#include <cassert>
#include <new>
#include <vector>
extern "C" int32_t kernel(void*);

namespace {
using namespace waveshare18;
struct Fixture {
    std::vector<uint16_t> native=std::vector<uint16_t>(pixels);
    std::vector<uint32_t> backing=std::vector<uint32_t>((bytes+sizeof(RaithPixels::WireDelta))/4);
    uint8_t* wire=reinterpret_cast<uint8_t*>(backing.data());
    RaithPixels::WireDelta* meta=new(wire+bytes) RaithPixels::WireDelta{};
    unsigned step=0;
};
int32_t render(void* u,uint16_t* out,uint32_t w,uint32_t h){
    auto& f=*static_cast<Fixture*>(u);
    assert(out==f.native.data()&&w==W&&h==H);
    if(f.step==6)return 0;
    auto& d=*f.meta;
    d.width=f.step<4?W:H;d.height=f.step<4?H:W;
    d.force_full=(f.step==0||f.step==4);
    if(f.step==0)for(size_t i=0;i<pixels;++i)out[i]=uint16_t(i*123u);
    if(f.step==2){out[3*d.width+7]^=0x1000;out[5*d.width+12]^=1;}
    if(f.step==3)out[pixels-1]^=1;
    if(f.step==4)for(size_t i=0;i<pixels;++i)out[i]=uint16_t(i*17u);
    if(f.step==5)out[0]^=1;
    return 1;
}
int32_t present(void* u,const uint8_t* out,uint32_t w,uint32_t h){
    auto& f=*static_cast<Fixture*>(u);
    assert(out==f.wire&&w==W&&h==H);
    const auto& d=*f.meta;
    for(size_t i=0;i<pixels;++i)assert((uint16_t(out[2*i])<<8|out[2*i+1])==f.native[i]);
    auto expect=[&](unsigned x0,unsigned y0,unsigned x1,unsigned y1){
        assert(d.x0==x0&&d.y0==y0&&d.x1==x1&&d.y1==y1);
    };
    switch(f.step){
        case 0: expect(0,0,W,H);break;
        case 1: expect(0,0,0,0);break;
        case 2: expect(6,3,14,6);break;
        case 3: expect(W-2,H-1,W,H);break;
        case 4: expect(0,0,H,W);break;
        case 5: expect(0,0,2,1);break;
        default: assert(false);
    }
    ++f.step;
    return 0;
}
}
int main(){
    Fixture f;
    RaithKernelContext ctx{1,W,H,f.wire,bytes,f.native.data(),pixels,&f,render,present};
    assert(kernel(&ctx)==0&&f.step==6);
}
