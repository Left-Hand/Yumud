#pragma once


#include "hal/gpio/pin.hpp"

// https://wiki.lckfb.com/zh-hans/tkx/tkx-stm32f407vxt6/module/control/jq8900-voice-broadcast-module.html

namespace ymd::drivers{


namespace jq8900{

namespace transport{
void onewire_blocking_write_leading(hal::PinErased pin);
void onewire_blocking_write_byte(hal::PinErased pin, const uint8_t byte);
}


enum class Command:uint8_t{
    Clear = 0x0A,
    ConfirmDisc = 0x0B,
    SetVolume = 0x0C,
    SetEQ = 0x0D,
    SetRepMode = 0x0e,
    SetChannel = 0x0f,
    SetInterruptDisc,
    Play,
    Pause,
    Stop,
    PrevDisc,
    NextDisc,
    PrevMenu,
    NextMenu,
    SelectSdCard,
    SelectUDisk,
    SelectFlash,
    Sleep,

};


// class JQ8900{
// public: 

// private:
//     using Transport = JQ8900_Transport;
//     Transport transport_;


//     void send_line(const uint8_t value, const Command cmd);
//     void send_num(const int value);
// public:
//     JQ8900(hal::PinErased ser):transport_(ser){};

//     void init(){
//         transport_.init();
//     }
//     void set_volume(const uint8_t value){send_line(value, Command::SetVolume);}
//     void play_disc(const uint8_t value){send_line(value, Command::SetDisc);}

// };
}




}