#pragma once

#include "../spi_base.hpp"
#include "core/clock/clock.hpp"
#include "hal/gpio/pin.hpp"

namespace ymd::hal{


#if 0
class SoftSpi final: public SpiBase{
protected:
    hal::PinErased  sclk_pin_;
    hal::PinErased  mosi_pin_;
    hal::PinErased  miso_pin_;

    uint16_t delays = 100;
    SpiWordSize wordsize_ = SpiWordSize::OneByte;
    bool is_msb_ = true;

    __no_inline void delay_dur(){
        clock::delay(Microseconds(delays));
    }
    hal::HalResult lead(const SpiSlaveRank rank) {
        auto ret = SpiBase::lead(rank);
        delay_dur();
        return ret;
    }

    void trail() {
        sclk_pin_.set_high();
        delay_dur();
        SpiBase::trail();
    }
protected :
public:

    SoftSpi(
        hal::PinErased  sclk_pin,
        hal::PinErased  mosi_pin,
        hal::PinErased  miso_pin,
    ):
        sclk_pin_(sclk_pin),
        mosi_pin_(mosi_pin), 
        miso_pin_(miso_pin){;}

    SoftSpi(const SoftSpi &) = delete;
    SoftSpi(SoftSpi &&) = delete;

    void init(const SpiConfig & cfg) ;

    hal::HalResult blocking_write(const uint32_t data) {
        uint32_t dummy;
        blocking_transceive(dummy, data);
        return hal::HalResult::Ok();
    }

    hal::HalResult blocking_read(uint32_t & data) {
        uint32_t ret;
        static constexpr uint32_t dummy = 0;
        blocking_transceive(ret, dummy); 
        data = ret;
        return hal::HalResult::Ok();
    }

    hal::HalResult blocking_transceive(uint32_t & data_rx, const uint32_t data_tx)  ;

    hal::HalResult set_baudrate(const SpiBaudrate baud);
    hal::HalResult set_wordsize(const SpiWordSize wordsize)  {
        wordsize_ = wordsize;
        return HalResult::Ok();
    }

    hal::HalResult set_bitorder(const BitOrder bit_order)  {
        is_msb_ = (bit_order == MSB);
        return HalResult::Ok();
    }
};


#endif

}