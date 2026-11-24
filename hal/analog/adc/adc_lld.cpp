#include "adc_lld.hpp"
#include "core/sdk.hpp"
#include "ral/adc.hpp"

using namespace ymd;
#define SPL_INST_TYPE ADC_TypeDef
#define COPY_CONST(a,b) std::conditional_t<\
    std::is_const_v<std::decay_t<decltype(a)>>,\
    std::add_const_t<b *>,\
    std::remove_const_t<b *>>\

#define SPL_INST(x) (reinterpret_cast<COPY_CONST(x, SPL_INST_TYPE)>(x))
#define RAL_INST(x) (reinterpret_cast<COPY_CONST(x, ral::ADC_Def)>(x))

// #define ADC_ASSERT(cond, ...) if(bool(cond) == false) PANIC{__VA_ARGS__};
#define ADC_ASSERT(cond, ...)


namespace{


template<typename T>
static void store_volatile_with_u32(volatile T * p_reg, const uint32_t x){
    static_assert(sizeof(T) == 4);
    *reinterpret_cast<volatile uint32_t *>(p_reg) = x;
}

template<typename T>
static uint32_t load_volatile_to_u32(volatile T * p_reg){
    static_assert(sizeof(T) == 4);
    return *reinterpret_cast<volatile uint32_t *>(p_reg);
}

template<typename T>
static T load_volatile32(volatile T * p_reg){
    static_assert(sizeof(T) == 4);
    const uint32_t bits = *reinterpret_cast<volatile uint32_t *>(p_reg);
    return std::bit_cast<T>(bits);
}

template<typename T>
static void store_volatile_reg(volatile T * p_reg, const uint32_t x){
    *reinterpret_cast<volatile uint32_t *>(p_reg) = x;
}

}

namespace ymd::lld{

void adc_set_regular_trigger(void * p_inst, const hal::AdcRegularTrigger trigger){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR2>(SPL_INST(p_inst)->CTLR2);
    tempreg.EXTSEL = static_cast<uint8_t>(trigger);
    tempreg.EXTTRIG = (trigger != hal::AdcRegularTrigger::Software);
    SPL_INST(p_inst)->CTLR2 = std::bit_cast<uint32_t>(tempreg);
}

void adc_set_injected_trigger(void * p_inst, const hal::AdcInjectedTrigger trigger){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR2>(SPL_INST(p_inst)->CTLR2);
    tempreg.JEXTSEL = static_cast<uint8_t>(trigger);
    tempreg.JEXTTRIG = (trigger != hal::AdcInjectedTrigger::Software);
    SPL_INST(p_inst)->CTLR2 = std::bit_cast<uint32_t>(tempreg);
}

void adc_configure_ctrl1(void * p_inst, const hal::AdcCtrl1Flags flags){
    auto & ctrl1 = SPL_INST(p_inst)->CTLR1;
    store_volatile_with_u32(&ctrl1, flags.to_bits());
}

void adc_configure_ctrl2(void * p_inst, const hal::AdcCtrl2Flags flags){
    auto & ctrl2 = SPL_INST(p_inst)->CTLR2;
    store_volatile_with_u32(&ctrl2, flags.to_bits());
}

hal::AdcStatrFlags adc_get_status_flag(void * p_inst){
    const uint32_t bits = load_volatile_to_u32(&SPL_INST(p_inst)->STATR);
    return hal::AdcStatrFlags::from_bits(bits);
}

void adc_enable_interrupts(void * p_inst, hal::AdcStatrFlags flags){
    auto CTLR1 = load_volatile32(&RAL_INST(p_inst)->CTLR1);
    CTLR1.AWDIE = flags.analog_watchdog();
    CTLR1.JEOCIE = flags.injected_conv_finished();
    CTLR1.EOCIE = flags.regular_conv_finished();
    store_volatile_reg(&RAL_INST(p_inst)->CTLR1, std::bit_cast<uint32_t>(CTLR1));
}

hal::AdcStatrFlags adc_get_interrupt_flag(void * p_inst){
    const auto CTLR1 = load_volatile32(&RAL_INST(p_inst)->CTLR1);
    auto flag = adc_get_status_flag(p_inst);
    if(CTLR1.EOCIE == false) flag = flag & (~flag.EOC);
    if(CTLR1.JEOCIE == false) flag = flag & (~flag.JEOC);
    if(CTLR1.AWDIE == false) flag = flag & (~flag.AWD);
    return flag;
}

void adc_clear_status_flag(void * p_inst, hal::AdcStatrFlags flags){
    store_volatile_with_u32(&SPL_INST(p_inst)->STATR, ~flags.to_bits());
}

void adc_enable_auto_inject(void * p_inst, const Enable en){
    ADC_AutoInjectedConvCmd(SPL_INST(p_inst), (en == EN));
}

void adc_enable_dma(void * p_inst, const Enable en){
    RAL_INST(p_inst)->CTLR2.DMA = (en == EN);
}


void adc_enable_scan(void * p_inst, const Enable en){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR1>(SPL_INST(p_inst)->CTLR1);
    tempreg.SCAN = (en == EN);
    SPL_INST(p_inst)->CTLR1 = std::bit_cast<uint32_t>(tempreg);
}

void adc_enable_temp_vref(void * p_inst, const Enable en){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR2>(SPL_INST(p_inst)->CTLR2);
    tempreg.TSVREFE = (en == EN);
    SPL_INST(p_inst)->CTLR2 = std::bit_cast<uint32_t>(tempreg);
}


void adc_set_mode(void * p_inst, const hal::AdcDualMode mode){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR1>(SPL_INST(p_inst)->CTLR1);
    tempreg.DUALMOD = std::bit_cast<uint8_t>(mode);
    SPL_INST(p_inst)->CTLR1 = std::bit_cast<uint32_t>(tempreg);
};

void adc_set_pga(void * p_inst, const hal::AdcPga pga){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR1>(SPL_INST(p_inst)->CTLR1);
    tempreg.PGA = std::bit_cast<uint8_t>(pga);
    SPL_INST(p_inst)->CTLR1 = std::bit_cast<uint32_t>(tempreg);
}

void adc_enable_continous(void * p_inst, const Enable en){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR2>(SPL_INST(p_inst)->CTLR2);
    tempreg.CONT = (en == EN);
    SPL_INST(p_inst)->CTLR2 = std::bit_cast<uint32_t>(tempreg);
}

void adc_enable_right_align(void * p_inst, const Enable en){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR2>(SPL_INST(p_inst)->CTLR2);
    tempreg.ALIGN = en == DISEN;
    SPL_INST(p_inst)->CTLR2 = std::bit_cast<uint32_t>(tempreg);
}

void adc_configure_sampling(void * p_inst, const AdcSamplingConfig conf){
    auto * spl_inst = SPL_INST(p_inst);
    auto regs = conf.to_samptr();
    spl_inst->SAMPTR1 = regs[0];
    spl_inst->SAMPTR2 = regs[1];
}


void adc_configure_injected_sequence(void * p_inst, const AdcInjectedSequence seq){
    auto * spl_inst = SPL_INST(p_inst);
    auto reg = seq.to_isqr();
    spl_inst->ISQR = reg;
}


void adc_configure_regular_sequence(void * p_inst, const AdcRegularSequence seq){
    auto * spl_inst = SPL_INST(p_inst);
    auto regs = seq.to_rsqr();
    spl_inst->RSQR1 = regs[0];
    spl_inst->RSQR2 = regs[1];
    spl_inst->RSQR3 = regs[2];
}

void adc_cmd(void * p_inst, Enable en){
    ADC_Cmd(SPL_INST(p_inst), en == EN);
}

void adc_enable_buffer(void * p_inst, Enable en){
    ADC_BufferCmd(SPL_INST(p_inst), en == EN);
}

void adc_set_awd_thresholds(void * p_inst, const uint16_t low, const uint16_t high){
    SPL_INST(p_inst)->WDHTR = high;
    SPL_INST(p_inst)->WDLTR = low;
}

void adc_set_awd_dedicated_channel(void * p_inst, const hal::AdcChannelSelection ch){
    ADC_AnalogWatchdogSingleChannelConfig(SPL_INST(p_inst), static_cast<uint8_t>(ch));
}


void adc_start_calibration(void * p_inst){
    ADC_StartCalibration(SPL_INST(p_inst));
}

void adc_reset_calibration(void * p_inst){
    ADC_ResetCalibration(SPL_INST(p_inst));
}

bool adc_get_calibration_status(void * p_inst){
    return ADC_GetCalibrationStatus(SPL_INST(p_inst)) != RESET;
}


bool adc_get_calibration_reset_status(void * p_inst){
    return ADC_GetResetCalibrationStatus(SPL_INST(p_inst)) != RESET;
}


[[nodiscard]] uint32_t adc_get_regular_conversion_value(void * p_inst){
    const auto reg_value = (SPL_INST(p_inst)->RDATAR);
    return uint32_t(reg_value & 0xffff);
}

[[nodiscard]] int32_t adc_get_injected_conversion_value(void * p_inst, const Nth rank){
    auto spl_inst = SPL_INST(p_inst);

    {
        static_assert(__builtin_offsetof(SPL_INST_TYPE, IDATAR1) + 4 == __builtin_offsetof(SPL_INST_TYPE, IDATAR2));
        static_assert(__builtin_offsetof(SPL_INST_TYPE, IDATAR2) + 4 == __builtin_offsetof(SPL_INST_TYPE, IDATAR3));
        static_assert(__builtin_offsetof(SPL_INST_TYPE, IDATAR3) + 4 == __builtin_offsetof(SPL_INST_TYPE, IDATAR4));
    }

    static constexpr size_t BASE_OFFSET = __builtin_offsetof(SPL_INST_TYPE, IDATAR1);
    auto base = (volatile uint32_t *)(reinterpret_cast<uintptr_t>(spl_inst) + BASE_OFFSET);
    const auto reg_value = base[rank.count()];
    return int16_t(reg_value & 0xffff);
}

[[nodiscard]] std::array<int32_t, 4> adc_get_injected_conversion_values(void * p_inst){
    auto spl_inst = SPL_INST(p_inst);
    static constexpr size_t BASE_OFFSET = __builtin_offsetof(SPL_INST_TYPE, IDATAR1);
    auto base = (volatile uint32_t *)(reinterpret_cast<uintptr_t>(spl_inst) + BASE_OFFSET);
    return {
        static_cast<int32_t>(int16_t(base[0] & 0xffff)),
        static_cast<int32_t>(int16_t(base[1] & 0xffff)),
        static_cast<int32_t>(int16_t(base[2] & 0xffff)),
        static_cast<int32_t>(int16_t(base[3] & 0xffff)),
    };
}

void adc_set_injected_conversion_offset(void * p_inst, const Nth rank, uint16_t offset){
    auto spl_inst = SPL_INST(p_inst);

    {
        static_assert(__builtin_offsetof(SPL_INST_TYPE, IOFR1) + 4 == __builtin_offsetof(SPL_INST_TYPE, IOFR2));
        static_assert(__builtin_offsetof(SPL_INST_TYPE, IOFR2) + 4 == __builtin_offsetof(SPL_INST_TYPE, IOFR3));
        static_assert(__builtin_offsetof(SPL_INST_TYPE, IOFR3) + 4 == __builtin_offsetof(SPL_INST_TYPE, IOFR4));
    }

    static constexpr size_t BASE_OFFSET = __builtin_offsetof(SPL_INST_TYPE, IOFR1);
    auto base = (volatile uint32_t *)(reinterpret_cast<uintptr_t>(spl_inst) + BASE_OFFSET);
    base[rank.count()] = uint32_t(offset);
}

void adc_software_start_regular_conversion(void * p_inst){
    ADC_SoftwareStartConvCmd(SPL_INST(p_inst), ENABLE);
}

void adc_software_start_injected_conversion(void * p_inst){
    ADC_SoftwareStartInjectedConvCmd(SPL_INST(p_inst), ENABLE);
}


void adc_enable_regular_burst(void * p_inst, const Enable en){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR1>(SPL_INST(p_inst)->CTLR1);
    tempreg.DISCEN = (en == EN);
    SPL_INST(p_inst)->CTLR1 = std::bit_cast<uint32_t>(tempreg);
}

void adc_enable_injected_burst(void * p_inst, const Enable en){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR1>(SPL_INST(p_inst)->CTLR1);
    tempreg.JDISCEN = (en == EN);
    SPL_INST(p_inst)->CTLR1 = std::bit_cast<uint32_t>(tempreg);
}

void adc_set_regular_burst_count(void * p_inst, const uint8_t count){
    ADC_ASSERT(count >= 1 && count <= 8);
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR1>(SPL_INST(p_inst)->CTLR1);
    tempreg.DISCNUM = count - 1;
    SPL_INST(p_inst)->CTLR1 = std::bit_cast<uint32_t>(tempreg);
}



#if 0



void adc_enable_it(void * p_inst, const hal::AdcIT it, const Enable en){
    ADC_ITConfig(SPL_INST(p_inst), static_cast<uint16_t>(it), en == EN ? ENABLE : DISABLE);
}

bool adc_get_it_status(const void * p_inst, const hal::AdcIT it){
    return ADC_GetITStatus(SPL_INST(p_inst), static_cast<uint16_t>(it)) != RESET;
}

void adc_clear_it(void * p_inst, const hal::AdcIT it){
    ADC_ClearITPendingBit(SPL_INST(p_inst), static_cast<uint16_t>(it));
}


bool adc_get_flag_status(const void * p_inst, const hal::AdcFlag flag){
    return ADC_GetFlagStatus(SPL_INST(p_inst), static_cast<uint8_t>(flag)) != RESET;
}

void adc_clear_flag(void * p_inst, const hal::AdcFlag flag){
    ADC_ClearFlag(SPL_INST(p_inst), static_cast<uint8_t>(flag));
}



bool adc_get_software_start_status(const void * p_inst){
    return ADC_GetSoftwareStartConvStatus(SPL_INST(p_inst)) != RESET;
}

#endif


static_assert(AdcInjectedSequence::from_default().add(hal::AdcChannelSelection::CH1).to_isqr() == uint32_t((0u << 20) | (1u)));
static_assert(AdcInjectedSequence::from_default()
    .add(hal::AdcChannelSelection::CH1)
    .add(hal::AdcChannelSelection::CH4)
    .to_isqr() == uint32_t((1u << 20) | (1u) | (4u << 5)));
static_assert(AdcInjectedSequence::from_default()
    .add(hal::AdcChannelSelection::CH1)
    .add(hal::AdcChannelSelection::CH4)
    .add(hal::AdcChannelSelection::CH5)
    .add(hal::AdcChannelSelection::CH9)
    .to_isqr() == uint32_t((3u << 20) | (1u) | (4u << 5) | (5u << 10) | (9u << 15)));

[[maybe_unused]] static void test_AdcRegularSequence(){
    {
        static constexpr auto SEQ = AdcRegularSequence::from_default()
            .add(hal::AdcChannelSelection::CH1)
            .add(hal::AdcChannelSelection::CH4)
            .add(hal::AdcChannelSelection::CH5)
            .add(hal::AdcChannelSelection::CH6)
            .add(hal::AdcChannelSelection::CH7)
            .add(hal::AdcChannelSelection::CH8)
            .add(hal::AdcChannelSelection::CH9)
        ;
        static_assert((SEQ.to_rsqr()[0] >> 20) == 6);
        static_assert((SEQ.to_rsqr()[1]) == uint32_t(hal::AdcChannelSelection::CH9));
        static_assert(SEQ.len == 7);
    }


    // 6 channels → L=5, SQ1..SQ6 in RSQR3
    {

        constexpr auto seq = AdcRegularSequence::from_default()
            .add(hal::AdcChannelSelection::CH3)
            .add(hal::AdcChannelSelection::CH5)
            .add(hal::AdcChannelSelection::CH7)
            .add(hal::AdcChannelSelection::CH9)
            .add(hal::AdcChannelSelection::CH1)
            .add(hal::AdcChannelSelection::CH4);
        static_assert((seq.to_rsqr()[0] >> 20) == 5);
        static_assert(seq.to_rsqr()[2] == (3u | (5u<<5) | (7u<<10) | (9u<<15) | (1u<<20) | (4u<<25)));
    }

    // 7 channels, SQ7 in RSQR2[4:0]
    static_assert(AdcRegularSequence::from_default()
        .add(hal::AdcChannelSelection::CH1)
        .add(hal::AdcChannelSelection::CH2)
        .add(hal::AdcChannelSelection::CH3)
        .add(hal::AdcChannelSelection::CH4)
        .add(hal::AdcChannelSelection::CH5)
        .add(hal::AdcChannelSelection::CH6)
        .add(hal::AdcChannelSelection::CH7)
        .to_rsqr()[1] == 7u);

    // 13 channels, SQ13 in RSQR1[4:0]
    static_assert(AdcRegularSequence::from_default()
        .add(hal::AdcChannelSelection::CH1)
        .add(hal::AdcChannelSelection::CH2)
        .add(hal::AdcChannelSelection::CH3)
        .add(hal::AdcChannelSelection::CH4)
        .add(hal::AdcChannelSelection::CH5)
        .add(hal::AdcChannelSelection::CH6)
        .add(hal::AdcChannelSelection::CH7)
        .add(hal::AdcChannelSelection::CH8)
        .add(hal::AdcChannelSelection::CH9)
        .add(hal::AdcChannelSelection::CH1)
        .add(hal::AdcChannelSelection::CH2)
        .add(hal::AdcChannelSelection::CH3)
        .add(hal::AdcChannelSelection::CH4)
        .to_rsqr()[0] == uint32_t((12u << 20) | 4u));

    {
        constexpr auto conf = AdcSamplingConfig::from_default()
            .set(hal::AdcChannelSelection::CH1, hal::AdcSampleCycles::T71_5)
            .set(hal::AdcChannelSelection::CH9, hal::AdcSampleCycles::T239_5)
            .set(hal::AdcChannelSelection::TEMP, hal::AdcSampleCycles::T41_5);

        static_assert(conf.to_samptr()[0] == uint32_t(uint32_t(4u << 18)));
        static_assert(conf.to_samptr()[1] == uint32_t(uint32_t(7u << 27) | uint32_t(6u << 3)));
    }

}


}