#pragma once


#include "core/utils/nth.hpp"

#include "hal/sysmisc/nvic/nvic.hpp"
#include "dma_primitive.hpp"

namespace ymd::lld{


void dma_enable_rcc(const Nth nth, Enable en);

void dma_set_mem_and_periph_wordsize(
    void * p_inst,
    const hal::DmaWordSize mem_wordsize, 
    const hal::DmaWordSize periph_wordsize
);


static constexpr IRQn dma_to_irqn(const Nth dma_nth, const Nth ch_sel_nth){
    switch(dma_nth.count()){
        #ifdef DMA1_PRESENT
        case 1:
            switch(ch_sel_nth.count()){
                case 1: return DMA1_Channel1_IRQn;
                case 2: return DMA1_Channel2_IRQn;
                case 3: return DMA1_Channel3_IRQn;
                case 4: return DMA1_Channel4_IRQn;
                case 5: return DMA1_Channel5_IRQn;
                case 6: return DMA1_Channel6_IRQn;
                case 7: return DMA1_Channel7_IRQn;
                #if defined(DMA1_Channel8)
                case 8: return DMA1_Channel8_IRQn;
                #endif
            }
            break;
        #endif
        #ifdef DMA2_PRESENT
        case 2:
            switch(ch_sel_nth.count()){
                case 1: return DMA2_Channel1_IRQn;
                case 2: return DMA2_Channel2_IRQn;
                case 3: return DMA2_Channel3_IRQn;
                case 4: return DMA2_Channel4_IRQn;
                case 5: return DMA2_Channel5_IRQn;
                case 6: return DMA2_Channel6_IRQn;
                case 7: return DMA2_Channel7_IRQn;
                case 8: return DMA2_Channel8_IRQn;
                case 9: return DMA2_Channel9_IRQn;
                case 10: return DMA2_Channel10_IRQn;
                case 11: return DMA2_Channel11_IRQn;
            }
            break;
        #endif
    }
    __builtin_trap();
}


Nth dma_calc_nth(const uint32_t p_inst_base);
Nth dma_calc_chsel_nth(const uint32_t p_inst_base);


}