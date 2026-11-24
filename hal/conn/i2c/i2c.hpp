#pragma once

#include "i2c_base.hpp"
#include "hal/gpio/pin.hpp"

namespace ymd::hal{


class I2c final: public I2cBase{
public:

    I2c(void * inst);

    [[nodiscard]] HalResult write(const uint32_t data);
    [[nodiscard]] HalResult read(uint8_t & data, const Ack ack);
    void init(const uint32_t baudrate);
    void reset();
    bool locked();
    [[nodiscard]] HalResult unlock_bus();
    void enable_hw_timeout(const Enable en);

    hal::PinErased  & scl() {return scl_;}
    hal::PinErased  & sda() {return scl_;}
private:
    void * p_inst_;
    hal::PinErased  scl_;
    hal::PinErased  sda_;

    void enable_rcc(const Enable en);
    [[nodiscard]] HalResult lead(const I2cSlaveAddrWithRw req);
    void trail();
};


}