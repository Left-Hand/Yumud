#include "adc_lld.hpp"
#include "core/sdk.hpp"
#include "ral/adc.hpp"

using namespace ymd;

#define COPY_CONST(a,b) std::conditional_t<\
    std::is_const_v<std::decay_t<decltype(a)>>,\
    std::add_const_t<b *>,\
    std::remove_const_t<b *>>\

#define SPL_INST(x) (reinterpret_cast<COPY_CONST(x, ADC_TypeDef)>(x))
#define RAL_INST(x) (reinterpret_cast<COPY_CONST(x, ral::ADC_Def)>(x))

// #define ADC_ASSERT(cond, ...) if(bool(cond) == false) PANIC{__VA_ARGS__};
#define ADC_ASSERT(cond, ...)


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

void adc_enable_auto_inject(void * p_inst, const Enable en){
    ADC_AutoInjectedConvCmd(SPL_INST(p_inst), (en == EN));
}


void adc_set_regular_quantity(void * p_inst, const uint8_t quantity){
    ADC_ASSERT(quantity <= MAX_REGULAR_CHANNELS);
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR1>(SPL_INST(p_inst)->CTLR1);
    tempreg.DISCNUM = quantity - 1;
    SPL_INST(p_inst)->CTLR1 = std::bit_cast<uint32_t>(tempreg);
}

void adc_set_injected_quantity(void * p_inst, const uint8_t quantity){
    ADC_ASSERT(quantity <= MAX_INJECTED_CHANNELS);
    auto tempreg = std::bit_cast<ral::R32_ADC_ISQR>(SPL_INST(p_inst)->ISQR);
    tempreg.JL = quantity - 1;
    SPL_INST(p_inst)->ISQR = std::bit_cast<uint32_t>(tempreg);
}


void adc_configure_regular_channel(void * p_inst, const uint8_t rank, const hal::AdcChannelConfig & cfg){
    ADC_ASSERT(rank != 0);
    ADC_ASSERT(rank <= MAX_REGULAR_CHANNELS);

    #if 1
    ADC_RegularChannelConfig(
        SPL_INST(p_inst),
        static_cast<uint8_t>(cfg.ch_sel),
        rank,
        static_cast<uint8_t>(cfg.sample_cycles)
    );
    #else

    uint8_t ch = std::bit_cast<uint8_t>(cfg.ch_sel);
    uint8_t offset = ((ch > 10) ? ch - 10 : ch) * 3;
    volatile uint32_t & reg = ((ch > 10) ? SPL_INST(p_inst)->SAMPTR2 : SPL_INST(p_inst)->SAMPTR1);

    auto convert_mask = [&](uint32_t tempreg) -> uint32_t {
        tempreg &= ~(uint32_t(0b111 << offset));
        tempreg |= (std::bit_cast<uint8_t>(cfg.sample_cycles) << offset);
        return tempreg;
    };

    reg = convert_mask(static_cast<uint32_t>(reg));
    #endif
}

void adc_configure_injected_channel(void * p_inst, const uint8_t rank, const hal::AdcChannelConfig & cfg){
    ADC_ASSERT(rank != 0, rank);
    ADC_ASSERT(rank <= MAX_INJECTED_CHANNELS, rank);

    ADC_InjectedChannelConfig(
        SPL_INST(p_inst),
        static_cast<uint8_t>(cfg.ch_sel),
        rank,
        static_cast<uint8_t>(cfg.sample_cycles)
    );
}



void adc_enable_dma(void * p_inst, const Enable en){
    RAL_INST(p_inst)->CTLR2.DMA = (en == EN);
}

void adc_enable_singleshot(void * p_inst, const Enable en){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR1>(SPL_INST(p_inst)->CTLR1);
    tempreg.DISCEN = (en == EN);
    SPL_INST(p_inst)->CTLR1 = std::bit_cast<uint32_t>(tempreg);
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


void adc_set_mode(void * p_inst, const hal::AdcMode mode){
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

#if 0

void adc_enable_regular_discontinuous(void * p_inst, const Enable en){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR1>(SPL_INST(p_inst)->CTLR1);
    tempreg.DISCEN = (en == EN);
    SPL_INST(p_inst)->CTLR1 = std::bit_cast<uint32_t>(tempreg);
}

void adc_set_regular_discontinuous_count(void * p_inst, const uint8_t count){
    ADC_ASSERT(count >= 1 && count <= 8);
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR1>(SPL_INST(p_inst)->CTLR1);
    tempreg.DISCNUM = count - 1;
    SPL_INST(p_inst)->CTLR1 = std::bit_cast<uint32_t>(tempreg);
}

void adc_enable_injected_discontinuous(void * p_inst, const Enable en){
    auto tempreg = std::bit_cast<ral::R32_ADC_CTLR1>(SPL_INST(p_inst)->CTLR1);
    tempreg.JDISCEN = (en == EN);
    SPL_INST(p_inst)->CTLR1 = std::bit_cast<uint32_t>(tempreg);
}


void adc_enable_awd(void * p_inst, const hal::AdcAnalogWatchdog awd){
    ADC_AnalogWatchdogCmd(SPL_INST(p_inst), static_cast<uint32_t>(awd));
}


void adc_set_awd_thresholds(void * p_inst, const uint16_t high, const uint16_t low){
    ADC_AnalogWatchdogThresholdsConfig(SPL_INST(p_inst), high, low);
}

void adc_set_awd_channel(void * p_inst, const hal::AdcChannelSelection ch){
    ADC_AnalogWatchdogSingleChannelConfig(SPL_INST(p_inst), static_cast<uint8_t>(ch));
}


void adc_start_calibration(void * p_inst){
    ADC_StartCalibration(SPL_INST(p_inst));
}

void adc_reset_calibration(void * p_inst){
    ADC_ResetCalibration(SPL_INST(p_inst));
}

bool adc_get_calibration_status(const void * p_inst){
    return ADC_GetCalibrationStatus(SPL_INST(p_inst)) != RESET;
}

bool adc_get_reset_calibration_status(const void * p_inst){
    return ADC_GetResetCalibrationStatus(SPL_INST(p_inst)) != RESET;
}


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


void adc_software_start(void * p_inst){
    ADC_SoftwareStartConvCmd(SPL_INST(p_inst), ENABLE);
}

void adc_software_start_injected(void * p_inst){
    ADC_SoftwareStartInjectedConvCmd(SPL_INST(p_inst), ENABLE);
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


        {
        // 1 channel, rank 1 → RSQR3[4:0], L=0
        static_assert(AdcRegularSequence::from_default()
            .add(hal::AdcChannelSelection::CH1)
            .to_rsqr() == std::array<uint32_t, 3>{uint32_t(0u << 20), 0u, 1u});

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
            .add(hal::AdcChannelSelection::CH1, hal::AdcSampleCycles::T71_5)
            .add(hal::AdcChannelSelection::CH9, hal::AdcSampleCycles::T239_5)
            .add(hal::AdcChannelSelection::TEMP, hal::AdcSampleCycles::T41_5);

        static_assert(conf.to_samptr()[0] == uint32_t(uint32_t(4u << 18)));
        static_assert(conf.to_samptr()[1] == uint32_t(uint32_t(7u << 27) | uint32_t(6u << 3)));
    }

    }
}


}