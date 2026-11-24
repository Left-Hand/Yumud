#pragma once

#include <optional>
#include "core/utils/Option.hpp"

#include "hal/conn/bus_base.hpp"
#include "hal/conn/bus_enums.hpp"
#include "primitive/hal_result.hpp"
#include "spi_primitive.hpp"

namespace ymd::hal{


class [[nodiscard]] SpiBase{
public:

    #ifndef SPI_MAX_PINS
    static constexpr size_t SPI_MAX_PINS = 4;
    #endif

public:
    SpiBase(){;}
    SpiBase(const hal::SpiBase &) = delete;
    SpiBase(hal::SpiBase &&) = delete;


    HalResult borrow(const SpiSlaveRank rank){
        if(false == owner_.is_borrowed()){
            owner_.borrow(rank);
            return lead(rank);
        }else if(owner_.is_borrowed_by(rank)){
            owner_.borrow(rank);
            return lead(rank);
        }else{
            return hal::HalResult::OccuipedByOther;
        }
    }

    void lend(){
        this->trail();
        owner_.lend();
    }

    [[nodiscard]] bool is_occupied(){return owner_.is_borrowed();}
    [[nodiscard]] virtual hal::HalResult set_wordsize(const SpiWordSize wordsize) = 0;
    [[nodiscard]] virtual hal::HalResult set_baudrate(const SpiBaudrate baud) = 0;
    [[nodiscard]] virtual hal::HalResult set_bitorder(const BitOrder bitorder) = 0;



    void bind_cs_pin(
        const Nth nth,
        hal::PinErased  pin
    ){
        const auto index = nth.count();
        if(index >= SPI_MAX_PINS) __builtin_trap();
        pin.mode_outpp();
        pin.set_high();
        cs_port_.elements[index] = hal::NullablePinErased::from(pin);
    }


protected:
    struct CsPort{
        std::array<hal::NullablePinErased, SPI_MAX_PINS> elements;

        CsPort(){
            std::fill(elements.begin(), elements.end(), hal::NullablePinErased::from_null());
        }

        constexpr size_t size() const {
            return SPI_MAX_PINS;
        }
    } cs_port_;


    PeripheralOwnershipTracker owner_ = {};
    Option<size_t> last_selector_index_ = None;
    

    [[nodiscard]] hal::HalResult lead(const SpiSlaveRank rank){
        const auto index = rank.count();
        if(index >= SPI_MAX_PINS) __builtin_trap();
        auto pin = cs_port_.elements[index];
        if(pin.is_null())
            return hal::HalResult::NoSelecter;
        auto pin_santi = pin.unwrap_unchecked();
        pin_santi.set_low();
        last_selector_index_ = Some(index);
        return hal::HalResult::Ok();
    }

    void trail(){
        const auto index = last_selector_index_.unwrap();
        if(index >= SPI_MAX_PINS) __builtin_trap();
        auto pin = cs_port_.elements[index];
        auto pin_santi = pin.unwrap_unchecked();
        pin_santi.set_high();
        last_selector_index_ = None;
    }


};

}