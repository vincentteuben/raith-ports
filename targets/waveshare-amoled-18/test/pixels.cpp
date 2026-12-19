#include "raith_pixels.h"
#include <cassert>
#include <vector>
int main(){
    std::vector<uint16_t> native(65538);
    std::vector<uint8_t> wire(native.size()*2+8);
    for(unsigned i=0;i<native.size();++i)native[i]=uint16_t(i);
    for(unsigned sourceOffset:{0u,1u})for(unsigned destinationOffset:{0u,1u,2u,3u}){
        for(unsigned n:{0u,1u,2u,3u,65535u,65536u}){
            for(auto& c:wire)c=0xa7;
            RaithPixels::write_span(wire.data()+destinationOffset,native.data()+sourceOffset,n);
            for(unsigned i=0;i<n;++i){
                auto v=native[i+sourceOffset];
                assert(wire[destinationOffset+i*2]==uint8_t(v>>8));
                assert(wire[destinationOffset+i*2+1]==uint8_t(v));
            }
            if(destinationOffset)assert(wire[destinationOffset-1]==0xa7);
            assert(wire[destinationOffset+n*2]==0xa7);
        }
    }
    alignas(4) uint16_t alias[]={0x1234,0xabcd,0x55aa};
    auto* data=reinterpret_cast<uint8_t*>(alias);
    RaithPixels::write_span(data,alias,3);
    assert(data[0]==0x12&&data[1]==0x34&&data[2]==0xab&&data[3]==0xcd&&data[4]==0x55&&data[5]==0xaa);
}
