#include "crc_lld.hpp"
#include "core/sdk.hpp"

namespace ymd::lld{

void crc_reset(){
    CRC_ResetDR();
}

void crc_push_u32(const uint32_t x){
    CRC->DATAR = x;
}

uint32_t crc_get_result(){
    return CRC->DATAR;
}

}