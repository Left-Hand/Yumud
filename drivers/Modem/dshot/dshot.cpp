#include "dshot.hpp"

#include "hal/timer/timer_oc.hpp"
#include "hal/dma/dma.hpp"
#include "core/utils/default.hpp"
#include <ranges>


using namespace ymd;
using namespace ymd::hal;
using namespace ymd::drivers;
using namespace ymd::drivers::dshot;

void BurstDmaPwm::set_buf(std::span<const uint16_t> pbuf){
    pbuf_ = pbuf;
}


void BurstDmaPwm::invoke(){
    // PANIC{"hyw"};
    // PANIC{"hyw", std::hex, (uint32_t)&timer_oc_.cvr()};
    dma_channel_.init({
        .mode = DmaMode::BurstMemoryToPeriph, 
        .priority = DmaPriority::Ultra
    });
    


    dma_channel_.launch_transfer_mem2pph<
        DmaWordSize::TwoByte, DmaWordSize::TwoByte
    >(
        &timer_oc_.cvr(), pbuf_.data(), pbuf_.size()
    );
}

void BurstDmaPwm::install(){
    // PANIC{"hyw"};
    dma_channel_.init({
        .mode = DmaMode::BurstMemoryToPeriph, 
        .priority = DmaPriority::Ultra
    });
    
    timer_oc_.init(Default);
    timer_oc_.enable_cvr_sync(EN);
}

bool BurstDmaPwm::is_done(){
    return dma_channel_.pending_count() == 0;
}




BurstDmaPwm::BurstDmaPwm(hal::TimerOC & timer_oc):
    timer_oc_(timer_oc), 
    dma_channel_(timer_oc.dma().unwrap()){;}





