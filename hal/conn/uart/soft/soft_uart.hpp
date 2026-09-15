#pragma once

#include "../uart_base.hpp"
#include "hal/gpio/pin.hpp"

namespace ymd::hal{
class SoftUart final: public UartBase{
public:

    SoftUart(hal::PinErased  & tx_pin, hal::PinErased  & rx_pin): 
        tx_pin_(tx_pin), rx_pin_(rx_pin){;}

    void init(const Config & cfg);

    void tick();

    void set_tx_strategy(const CommStrategy tx_strategy);

    void set_rx_strategy(const CommStrategy rx_strategy);

    size_t try_write_bytes(std::span<const uint8_t> bytes){
        return tx_queue_.try_push(bytes);
    }

    size_t try_write_byte(const uint8_t byte){
        return tx_queue_.try_push(byte);
    }

    hal::PinErased  & tx_pin(){return tx_pin_;}
    hal::PinErased  & rx_pin(){return rx_pin_;}
    void set_parity(const Parity parity);

private:
    hal::PinErased  tx_pin_;
    hal::PinErased  rx_pin_;
    Parity parity_ = Parity::None;

    enum class ByteProg: int8_t{
        D0 = 0,D1,D2,D3,D4,D5,D6,D7,
        START,
        STOP,
        IDLE,
    };

    ByteProg prog_ = ByteProg::IDLE;

    uint8_t now_char_ = '\0';
    uint8_t fetch_next(){
        uint8_t ret;
        if(const auto quantity = tx_queue_.consume_one([&](uint8_t element){
            ret = element;
        });
            quantity == 0) __builtin_trap();
        return  ret;
    }
};
}
