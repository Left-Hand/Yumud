#include "dma.hpp"

#include "core/utils/nth.hpp"
#include "core/sdk.hpp"

using namespace ymd;
using namespace ymd::hal;

#define COPY_CONST(a,b) std::conditional_t<\
    std::is_const_v<std::decay_t<decltype(a)>>,\
    std::add_const_t<b *>,\
    std::remove_const_t<b *>>\

#define SPL_INST(x) (reinterpret_cast<COPY_CONST(p_inst_, DMA_Channel_TypeDef)>(x))
#define RAL_INST(x) (reinterpret_cast<COPY_CONST(x, ral::DMA_CH_Def)>(x))


namespace {


static constexpr uint32_t dma_calc_transfer_complete_mask(const Nth dma_nth, const Nth chsel_nth){
    switch(dma_nth.count()){
        #ifdef DMA1_PRESENT
        case 1:{
            constexpr size_t EVERY_SHIFT = 4u;
            return (0b10 << (EVERY_SHIFT * (chsel_nth.count() - 1)));
        }
        #endif
        #ifdef DMA2_PRESENT
        case 2:
            if(chsel_nth.count() <= 7){ 
                constexpr size_t EVERY_SHIFT = 4u;
                return (0b10 << (EVERY_SHIFT * (chsel_nth.count() - 1)));
            }else{
                constexpr size_t EVERY_SHIFT = 4u;
                return (0b10 << (EVERY_SHIFT * (chsel_nth.count() - 8)));
            }
        #endif
        default:
            break;
    }
    __builtin_trap();
}


static constexpr uint32_t dma_calc_transfer_onhalf_mask(const Nth dma_nth, const Nth chsel_nth){
    switch(dma_nth.count()){
        #ifdef DMA1_PRESENT
        case 1:{
            constexpr size_t EVERY_SHIFT = 4u;
            return (0b100 << (EVERY_SHIFT * (chsel_nth.count() - 1)));
        }
        #endif
        #ifdef DMA2_PRESENT
        case 2:
            if(chsel_nth.count() <= 7){ 
                constexpr size_t EVERY_SHIFT = 4u;
                return (0b100 << (EVERY_SHIFT * (chsel_nth.count() - 1)));
            }else{
                constexpr size_t EVERY_SHIFT = 4u;
                return (0b100 << (EVERY_SHIFT * (chsel_nth.count() - 8)));
            }
        #endif
        default:
            break;
    }
    __builtin_trap();
}


}



static volatile uint32_t & get_flag_clear_reg(
    [[maybe_unused]] const Nth dma_nth, 
    [[maybe_unused]] const Nth chsel_nth
){
    #if not defined(DMA2_PRESENT)
    return DMA1->INTFCR;
    #else
    if(dma_nth.count() == 2){
        if(chsel_nth.count() > 7) return DMA2_EXTEN->INTFCR;
        else return DMA2->INTFCR;
    }else{
        return DMA1->INTFCR;
    }
    #endif
}

static volatile uint32_t & get_flag_state_reg(
    [[maybe_unused]] const Nth dma_nth, 
    [[maybe_unused]] const Nth chsel_nth
){
    #if not defined(DMA2_PRESENT)
    return DMA1->INTFR;
    #else
    if(dma_nth.count() == 2){
        if(chsel_nth.count() > 7) return DMA2_EXTEN->INTFR;
        else return DMA2->INTFR;
    }else{
        return DMA1->INTFR;
    }
    #endif
}



void DmaChannel::set_src_and_dst_wordsize(
    const WordSize src_wordsize, 
    const WordSize dst_wordsize
){ 
    if(mode_.dst_is_periph()){
        lld::dma_set_mem_and_periph_wordsize(p_inst_, src_wordsize, dst_wordsize);
    }else{
        lld::dma_set_mem_and_periph_wordsize(p_inst_, dst_wordsize, src_wordsize);
    }
}


DmaChannel::DmaChannel(void * inst):
    p_inst_(inst), 
    dma_nth_(lld::dma_calc_nth(reinterpret_cast<uint32_t>(inst))),
    chsel_nth_(lld::dma_calc_chsel_nth(reinterpret_cast<uint32_t>(inst))),
    flag_clear_reg_(get_flag_clear_reg(dma_nth_, chsel_nth_)),
    flag_state_reg_(get_flag_state_reg(dma_nth_, chsel_nth_)),
    transfer_complete_mask_(dma_calc_transfer_complete_mask(dma_nth_, chsel_nth_)),
    transfer_onhalf_mask_(dma_calc_transfer_onhalf_mask(dma_nth_, chsel_nth_))
    {;}
    
void DmaChannel::enable_rcc(Enable en){
    lld::dma_enable_rcc(dma_nth_, en);
}


void DmaChannel::launch_transfer(uintptr_t dst_addr, uintptr_t src_addr, const size_t size){

    if(mode_.dst_is_periph()){
        RAL_INST(p_inst_) -> PADDR.BITS = dst_addr;
        RAL_INST(p_inst_) -> MADDR.BITS = src_addr;
    }else{
        RAL_INST(p_inst_) -> PADDR.BITS = src_addr;
        RAL_INST(p_inst_) -> MADDR.BITS = dst_addr;
    }
    RAL_INST(p_inst_) -> CNTR.BITS = size;
    clear_pending_flag_and_restart();
}


void DmaChannel::init(const Config & cfg){
    DMA_DeInit(SPL_INST(p_inst_));
    enable_rcc(EN);
    mode_ = cfg.mode;
    DMA_InitTypeDef DMA_InitStructure;

    DMA_InitStructure.DMA_Mode = cfg.mode.is_circular() ? DMA_Mode_Circular : DMA_Mode_Normal;

    switch(DmaDirection(cfg.mode).kind()){
        case DmaDirection::PeriphToBurstMemory :
            DMA_InitStructure.DMA_PeripheralBaseAddr = 0;
            DMA_InitStructure.DMA_MemoryBaseAddr = 0;
            DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
            DMA_InitStructure.DMA_BufferSize = 0;
            DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
            DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
            DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
            break;
            
        case DmaDirection::BurstMemoryToPeriph:
            DMA_InitStructure.DMA_PeripheralBaseAddr = 0;
            DMA_InitStructure.DMA_MemoryBaseAddr = 0;
            DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;
            DMA_InitStructure.DMA_BufferSize = 0;
            DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
            DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
            DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
            break;
        case DmaDirection::Synergy:
            DMA_InitStructure.DMA_PeripheralBaseAddr = 0;
            DMA_InitStructure.DMA_MemoryBaseAddr = 0;
            DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;
            DMA_InitStructure.DMA_BufferSize = 0;
            DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Enable;
            DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
            DMA_InitStructure.DMA_M2M = DMA_M2M_Enable;
            break;
        case DmaDirection::Distribute:
            DMA_InitStructure.DMA_PeripheralBaseAddr = 0;
            DMA_InitStructure.DMA_MemoryBaseAddr = 0;
            DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;
            DMA_InitStructure.DMA_BufferSize = 0;
            DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Enable;
            DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Disable;
            DMA_InitStructure.DMA_M2M = DMA_M2M_Enable;
            break;
    }

    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;

    DMA_InitStructure.DMA_Priority = static_cast<uint32_t>(cfg.priority) << 12;

    DMA_Init(SPL_INST(p_inst_), &DMA_InitStructure);
}

void DmaChannel::register_nvic(const NvicPriorityCode priority, const Enable en){
    const auto iqrn = lld::dma_to_irqn(dma_nth_, chsel_nth_);
    lld::nvic_set_irqn_priority(iqrn, priority);
    lld::nvic_enable_irqn(iqrn, en == EN);
}


[[nodiscard]] bool DmaChannel::is_transfer_complete(){
    uint32_t tempreg = static_cast<uint32_t>(flag_state_reg_);
    return tempreg & transfer_complete_mask_;
}

[[nodiscard]] bool DmaChannel::is_transfer_onhalf(){
    uint32_t tempreg = static_cast<uint32_t>(flag_state_reg_);
    return tempreg & transfer_onhalf_mask_;
}



void DmaChannel::clear_pending_flag_and_restart(){
    flag_clear_reg_ = (transfer_complete_mask_ | transfer_onhalf_mask_);

    RAL_INST(p_inst_)->CFGR.EN = 1;
}

size_t DmaChannel::pending_count(){
    return static_cast<size_t>(RAL_INST(p_inst_) -> CNTR.BITS);
}

void DmaChannel::enable_transfer_complete_interrupt(const Enable en){

    //write 1 clear
    flag_clear_reg_ = (transfer_complete_mask_);
    RAL_INST(p_inst_)->CFGR.TCIE = en == EN;
}

void DmaChannel::enable_transfer_onhalf_interrupt(const Enable en){
    //write 1 clear
    flag_clear_reg_ = (transfer_onhalf_mask_);
    RAL_INST(p_inst_)->CFGR.HTIE = en == EN;
}

