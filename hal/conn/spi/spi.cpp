#include "spi.hpp"
#include "core/sdk.hpp"
#include "core/system.hpp"
#include "core/debug/debug.hpp"

#include "hal/gpio/pin.hpp"

#include "spi_layout.hpp"

using namespace ymd;
using namespace ymd::hal;


static constexpr SpiPrescaler spi_calc_prescaler(
    const uint32_t aligned_bus_clk_freq, 
    const uint32_t baudrate
){
    uint32_t real_div = 2;
    uint8_t i = 0;

    while(real_div * baudrate < aligned_bus_clk_freq){
        real_div <<= 1;
        i++;
    }

    return SpiPrescaler(std::bit_cast<SpiPrescaler::Kind>(static_cast<uint8_t>(i & 0b111)));
}

namespace {
[[maybe_unused]] static constexpr Nth _spi_to_nth(const uintptr_t p_inst_base){
    switch(p_inst_base){
        #ifdef SPI1_PRESENT
        case SPI1_BASE:
            return Nth(1);
        #endif
        #ifdef SPI2_PRESENT
        case SPI2_BASE:
            return Nth(2);
        #endif
        #ifdef SPI3_PRESENT
        case SPI3_BASE:
            return Nth(3);
        #endif
    }
    __builtin_trap();
}


template<typename T>
static NullablePinErased into_erased_pin(){
    if constexpr(std::is_same_v<std::decay_t<T>, void>){
        return NullablePinErased::from_null();
    }else{
        const auto tag = T();
        return NullablePinErased::from(tag.into().erase());
    }
}

template<SpiRemap REMAP>
[[maybe_unused]] static NullablePinErased _spi_to_miso_pin(const Nth nth){
    switch(nth.count()){
        #ifdef SPI1_PRESENT
        case 1:
            return into_erased_pin<spi::miso_pin_t<1, REMAP>>();
        #endif
        #ifdef SPI2_PRESENT
        case 2:
            return into_erased_pin<spi::miso_pin_t<2, REMAP>>();
        #endif
        #ifdef SPI3_PRESENT
        case 3:
            return into_erased_pin<spi::miso_pin_t<3, REMAP>>();
        #endif
    }
    __builtin_trap();
}

template<SpiRemap REMAP>
[[maybe_unused]] static NullablePinErased _spi_to_mosi_pin(const Nth nth){
    switch(nth.count()){
        #ifdef SPI1_PRESENT
        case 1:
            return into_erased_pin<spi::mosi_pin_t<1, REMAP>>();
        #endif
        #ifdef SPI2_PRESENT
        case 2:
            return into_erased_pin<spi::mosi_pin_t<2, REMAP>>();
        #endif
        #ifdef SPI3_PRESENT
        case 3:
            return into_erased_pin<spi::mosi_pin_t<3, REMAP>>();
        #endif
    }
    __builtin_trap();
}

template<SpiRemap REMAP>
[[maybe_unused]] static NullablePinErased _spi_to_sclk_pin(const Nth nth){
    switch(nth.count()){
        #ifdef SPI1_PRESENT
        case 1:
            return into_erased_pin<spi::sclk_pin_t<1, REMAP>>();
        #endif
        #ifdef SPI2_PRESENT
        case 2:
            return into_erased_pin<spi::sclk_pin_t<2, REMAP>>();
        #endif
        #ifdef SPI3_PRESENT
        case 3:
            return into_erased_pin<spi::sclk_pin_t<3, REMAP>>();
        #endif
    }
    __builtin_trap();
}

template<SpiRemap REMAP>
[[maybe_unused]] static NullablePinErased _spi_to_hwcs_pin(const Nth nth){
    switch(nth.count()){
        #ifdef SPI1_PRESENT
        case 1:
            return into_erased_pin<spi::hwcs_pin_t<1, REMAP>>();
        #endif
        #ifdef SPI2_PRESENT
        case 2:
            return into_erased_pin<spi::hwcs_pin_t<2, REMAP>>();
        #endif
        #ifdef SPI3_PRESENT
        case 3:
            return into_erased_pin<spi::hwcs_pin_t<3, REMAP>>();
        #endif
    }
    __builtin_trap();
}


#define DEF_SPI_BIND_PIN_LAYOUTER(name)\
[[maybe_unused]] static NullablePinErased spi_to_##name##_pin(const Nth nth, const SpiRemap remap){\
    switch(remap){\
        case SpiRemap::_0: return _spi_to_##name##_pin<SpiRemap::_0>(nth);\
        case SpiRemap::_1: return _spi_to_##name##_pin<SpiRemap::_1>(nth);\
        case SpiRemap::_2: return _spi_to_##name##_pin<SpiRemap::_2>(nth);\
        case SpiRemap::_3: return _spi_to_##name##_pin<SpiRemap::_3>(nth);\
    }\
    __builtin_trap();\
}\

DEF_SPI_BIND_PIN_LAYOUTER(miso)
DEF_SPI_BIND_PIN_LAYOUTER(mosi)
DEF_SPI_BIND_PIN_LAYOUTER(sclk)
DEF_SPI_BIND_PIN_LAYOUTER(hwcs)

void spi_enable_rcc(const Nth nth, const Enable en){
    switch(nth.count()){
        #ifdef SPI1_PRESENT
        case 1:
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, (en == EN));
            return;
        #endif
        #ifdef SPI2_PRESENT
        case 2:
            RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, (en == EN));
            return;
        #endif
        #ifdef SPI3_PRESENT
        case 3:
            RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI3, (en == EN));
            return;
        #endif
    }
    __builtin_trap();
}

void spi_set_remap(const Nth nth, const SpiRemap remap){
    switch(nth.count()){
        #ifdef SPI1_PRESENT
        case 1:
            switch(remap){
                case SpiRemap::_0: return GPIO_PinRemapConfig(GPIO_Remap_SPI1, DISABLE);
                case SpiRemap::_1: return GPIO_PinRemapConfig(GPIO_Remap_SPI1, ENABLE);
                default: break;
            }
            break;
        #endif
        #ifdef SPI2_PRESENT
        case 2:
            switch(remap){
                case SpiRemap::_0: return; //SPI2 NO REMAP
                default: break;
            }
            break;
        #endif
        #ifdef SPI3_PRESENT
        case 3:
            switch(remap){
                case SpiRemap::_0: return GPIO_PinRemapConfig(GPIO_Remap_SPI3, DISABLE);
                case SpiRemap::_1: return GPIO_PinRemapConfig(GPIO_Remap_SPI3, ENABLE);
                default: break;
            }
            break;
        #endif
    }
    __builtin_trap();
}

[[nodiscard]] static uint32_t spi_get_periph_clk_freq(const Nth nth) {
    switch(nth.count()) {
        #ifdef SPI1_PRESENT
        case 1:
            return sys::clock::get_apb1_clk_freq();
            break;
        #endif

        #ifdef SPI2_PRESENT
        case 2:
            return sys::clock::get_apb2_clk_freq();
            break;
        #endif

        #ifdef SPI3_PRESENT
        case 3:
            return sys::clock::get_apb2_clk_freq();
            break;
        #endif
    }
    __builtin_trap();
}

}


Spi::Spi(ral::SPI_Def * inst):
    p_inst_(inst),
    inst_nth_(_spi_to_nth(reinterpret_cast<uintptr_t>(p_inst_)))
    {;}

    
void Spi::enable_rcc(const Enable en){
    spi_enable_rcc(inst_nth_, en);
}

void Spi::set_remap(const SpiRemap remap){
    spi_set_remap(inst_nth_, remap);
}


uint32_t Spi::get_periph_clk_freq() const noexcept {
    return spi_get_periph_clk_freq(inst_nth_);
}


void Spi::alter_to_pins(const SpiRemap remap){
    if(const auto may_pin = spi_to_mosi_pin(inst_nth_, remap); 
        not may_pin.is_null()){
        auto pin = may_pin.unwrap_unchecked();
        pin.mode_afpp();
    }

    if(const auto may_pin = spi_to_miso_pin(inst_nth_, remap); 
        not may_pin.is_null()){
        auto pin = may_pin.unwrap_unchecked();
        pin.mode_inflt();
    }

    if(const auto may_pin = spi_to_sclk_pin(inst_nth_, remap); 
        not may_pin.is_null()){
        auto pin = may_pin.unwrap_unchecked();
        pin.mode_afpp();
    }
    
    if(hw_cs_enabled_){
        if(const auto may_pin = spi_to_hwcs_pin(inst_nth_, remap); 
            not may_pin.is_null()){
            auto pin = may_pin.unwrap_unchecked();
            pin.mode_afpp();
        }
    }
}

void Spi::enable_hw_cs(const Enable en){

    #if 0
    auto && cs_pin = spi_to_hwcs_pin(p_inst_, remap);
    cs_pin.set_high();

    if(en == EN){
        cs_pin.mode_afpp();
    }else{
        cs_pin.outpp();
    }

    p_inst_->enable_soft_cs(!en);
    #else
    (void)(en);
    __builtin_trap();
    #endif
}


HalResult Spi::init(const SpiConfig & cfg){
	enable_rcc(EN);
    const auto remap = cfg.remap;

    set_remap(remap);
    alter_to_pins(remap);


    #if 1
    const SPI_InitTypeDef SPI_InitStructure = {
        .SPI_Direction = SPI_Direction_2Lines_FullDuplex,
        .SPI_Mode = SPI_Mode_Master,
        .SPI_DataSize = SPI_DataSize_8b,
        .SPI_CPOL = SPI_CPOL_High,
        .SPI_CPHA = SPI_CPHA_2Edge,
        .SPI_NSS = SPI_NSS_Soft,
        .SPI_BaudRatePrescaler = 0,
        .SPI_FirstBit = SPI_FirstBit_MSB,
        .SPI_CRCPolynomial = 7
    };
	SPI_Init(reinterpret_cast<SPI_TypeDef *>(p_inst_), &SPI_InitStructure);

    #endif


    #if 0
    p_inst_->enable_dualbyte(DISEN);
    p_inst_ -> set_bitorder(MSB);
    p_inst_->enable_soft_cs(EN);
    p_inst_->set_cpol(true);
    p_inst_->set_cpha(true);
    p_inst_->enable_bidi(DISEN);
    p_inst_->enable_i2s(DISEN);
    set_baudrate(cfg.baudrate);
    p_inst_->CRCR.CRCPOLY = 7;
    reinterpret_cast<SPI_TypeDef *>(p_inst_)->I2SCFGR &= ((uint16_t)0xF7FF);
    #endif

    if(const auto res = set_baudrate(cfg.baudrate);
        res.is_err()) return res;

    p_inst_->enable_spi(EN);
    while ((p_inst_->STATR.TXE) == RESET);
    p_inst_->DATAR.DR = 0;

    while ((p_inst_->STATR.RXNE) == RESET);
    p_inst_->DATAR.DR;

    return HalResult::Ok();
}


HalResult Spi::set_wordsize(const SpiWordSize wordsize){
    switch(wordsize){
        case SpiWordSize::OneByte:
            p_inst_->enable_dualbyte(DISEN);
            return HalResult::Ok();
            break;
        case SpiWordSize::TwoBytes:
            p_inst_->enable_dualbyte(EN);
            return HalResult::Ok();
            break;
    }
    __builtin_trap();
}



HalResult Spi::set_baudrate(const SpiBaudrate baud){
    if(baud.is<SpiPrescaler>()){
        return set_prescaler(baud.unwrap_as<SpiPrescaler>());
    }else if(baud.is<LeastFreq>()){
        return set_prescaler(
            spi_calc_prescaler(get_periph_clk_freq(), 
            baud.unwrap_as<LeastFreq>().count
        ));
    }else if(baud.is<NearestFreq>()){
        return set_prescaler(
            spi_calc_prescaler(get_periph_clk_freq(), 
            baud.unwrap_as<NearestFreq>().count
        ));
    }

    //should not reach here
    __builtin_trap();
}

HalResult Spi::set_prescaler(const SpiPrescaler prescaler){
    p_inst_ -> CTLR1.BR = std::bit_cast<uint8_t>(prescaler.kind());
    return HalResult::Ok();
}


HalResult Spi::set_bitorder(const BitOrder bitorder){
    p_inst_->set_bitorder(bitorder);
    return HalResult::Ok();
}

void Spi::on_interrupt(const SpiI2sIT it){
    (void)it;
}

void Spi::deinit(){
	enable_rcc(DISEN);
}

