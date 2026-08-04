#include <stddef.h>
#include <initializer_list>
#include <functional>
#include <type_traits>
#include <array>

#include "core/utils/nth.hpp"
#include "core/sdk.hpp"
#include "dma_lld.hpp"
#include "ral/ch32/ch32_common_dma_def.hpp"
#include "core/intrinsics/volatile.hpp"


using namespace ymd;


namespace ymd::lld{


void dma_set_mem_and_periph_wordsize(
    void * p_inst,
    const hal::DmaWordSize mem_wordsize, 
    const hal::DmaWordSize periph_wordsize
){ 
    auto * dma_ch = reinterpret_cast<ral::DMA_CH_Def *>(p_inst);
    intrinsics::modify_reg32(&dma_ch->CFGR, [&](auto reg){
        reg.MSIZE = static_cast<uint8_t>(mem_wordsize);
        reg.PSIZE = static_cast<uint8_t>(periph_wordsize);
        return reg;
    });
}


void dma_enable_rcc(const Nth nth, Enable en){
    #ifdef DMA2_PRESENT
    switch(nth.count()){
        case 1:
            RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, (en == EN));
            break;
        case 2:
            RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA2, (en == EN));
            break;
    }
    #else
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, (en == EN));
    #endif
}

Nth dma_calc_nth(const uint32_t p_inst_base){
    #ifdef DMA2_PRESENT
    return p_inst_base < DMA2_Channel1_BASE ? Nth(1) : Nth(2);
    #else
    return Nth(1);
    #endif
}

Nth dma_calc_chsel_nth(const uint32_t p_inst_base){
    const Nth dma_nth = dma_calc_nth(p_inst_base);
    switch(dma_nth.count()){
        #ifdef DMA1_PRESENT
        case 1:
            return Nth((p_inst_base - DMA1_Channel1_BASE) / 
                (DMA1_Channel2_BASE - DMA1_Channel1_BASE) + 1);
        #endif

        #ifdef DMA2_PRESENT
        case 2:
            if(p_inst_base < DMA2_Channel7_BASE){ 
                return Nth(((p_inst_base - DMA2_Channel1_BASE) / 
                    (DMA2_Channel2_BASE - DMA2_Channel1_BASE)) + 1);
            }else{
                return Nth(((p_inst_base - DMA2_Channel7_BASE) / 
                    (DMA2_Channel8_BASE - DMA2_Channel7_BASE)) + 7);
            }
        #endif

    }
    __builtin_trap();
}


}