#include "adc_utils.hpp"
#include "hal/gpio/pin.hpp"
#include "core/sdk.hpp"

namespace ymd::hal::adc::details{


void install_pin(const AdcChannelSelection sel){

    PortSource port = PortSource('\0');
    size_t pin_index = 0;
    
    {
        switch(sel){
            case AdcChannelSelection::CH0 ... AdcChannelSelection::CH7:
                // A0 ~ A7
                port = PortSource('A');
                pin_index = size_t(static_cast<uint8_t>(sel));
                break;
            case AdcChannelSelection::CH8 ... AdcChannelSelection::CH9:
                // B0 ~ B1
                port = PortSource('B');
                pin_index = size_t((static_cast<uint8_t>(sel) - 8));
                break;
            case AdcChannelSelection::CH10 ... AdcChannelSelection::CH15:
                // C0 ~ C5
                port = PortSource('C');
                pin_index = size_t((static_cast<uint8_t>(sel) - 10));
                break;

            case AdcChannelSelection::TEMP:
            case AdcChannelSelection::VREF:
                //不是外置引脚，do nothing
                return;
        }
    };
    if(port == PortSource('\0')) return;
    const auto p_inst = (lld::portsource_to_inst(port));
    const auto pin_index_adjusted = (lld::gpio_fix_index(p_inst, pin_index));
    auto pin = hal::PinErased::from_raw_parts(p_inst, pin_index_adjusted);
    pin.mode_inana();

}
}