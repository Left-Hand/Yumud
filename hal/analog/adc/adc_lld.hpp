#include "core/constants/enums.hpp"
#include "adc_primitive.hpp"

namespace ymd::lld{


#if  defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
    || defined(CH32V30x_D8) || defined(CH32V30x_D8C) \
    || defined(CH32L103) 
struct [[nodiscard]] AdcSamplingConfig final{
    //对应ADC_SAMPTR1, ADC_SAMPTR2
    uint32_t regs[2];

    static constexpr AdcSamplingConfig from_default(){
        return AdcSamplingConfig{
            .regs = {0, 0},
        };
    }

    constexpr AdcSamplingConfig & 
    add(const hal::AdcChannelSelection ch_sel, const hal::AdcSampleCycles sample_cycles){
        size_t shifts = static_cast<size_t>(ch_sel) * 3;
        size_t reg_index = 1;

        if(shifts > 9 * 3){
            reg_index = 0;
            shifts -= 10 * 3;
        }

        uint32_t addition = static_cast<uint32_t>(sample_cycles) << shifts;
        regs[reg_index] |= addition;
        return *this;
    }

    //对应ADC_SAMPTR1, ADC_SAMPTR2
    constexpr std::array<uint32_t, 2> to_samptr() const {
        return {regs[0], regs[1]};
    }
};

struct [[nodiscard]] AdcInjectedSequence final{
    uint32_t reg;
    uint32_t len;

    static constexpr AdcInjectedSequence from_default(){
        return AdcInjectedSequence{.reg = {0}, .len = {0}};
    }

    constexpr AdcInjectedSequence & 
    add(const hal::AdcChannelSelection ch_sel){
        if(len > hal::ADC_INJECTED_CHANNELS_COUNT) __builtin_trap();

        size_t shifts = static_cast<size_t>(len) * 5;

        uint32_t addition = static_cast<uint32_t>(ch_sel) << shifts;
        reg |= addition;
        len ++;
        return *this;
    }

    constexpr uint32_t to_isqr() const {
        return reg | uint32_t((len - 1) << 20);
    }
};



struct [[nodiscard]] AdcRegularSequence final{
    uint32_t reg[3];
    uint32_t len;

    static constexpr AdcRegularSequence from_default(){
        return AdcRegularSequence{.reg = {0, 0}, .len = {0}};
    }

    constexpr AdcRegularSequence & 
    add(const hal::AdcChannelSelection ch_sel){
        if(len > hal::ADC_REGULAR_CHANNELS_COUNT) __builtin_trap();

        size_t reg_index = 2;
        size_t shifts = static_cast<size_t>(len) * 5;

        auto rescale = [&]{
            if(shifts >= 5 * 6){
                shifts -= 30;
                reg_index -= 1;
            }
        };

        rescale();
        rescale();

        uint32_t addition = static_cast<uint32_t>(ch_sel) << shifts;
        reg[reg_index] |= addition;
        len ++;
        return *this;
    }

    constexpr std::array<uint32_t, 3> to_rsqr() const {
        return {
            uint32_t(reg[0] | uint32_t((len - 1) << 20)),
            reg[1],
            reg[2],
        };
    }
};




#endif

void adc_set_regular_trigger(void * p_inst, const hal::AdcRegularTrigger trigger);

void adc_set_injected_trigger(void * p_inst, const hal::AdcInjectedTrigger trigger);

void adc_configure_sampling(void * p_inst, const AdcSamplingConfig conf);

void adc_configure_injected_sequence(void * p_inst, const AdcInjectedSequence seq);

void adc_configure_regular_sequence(void * p_inst, const AdcRegularSequence seq);

void adc_set_regular_quantity(void * p_inst, const uint8_t quantity);

void adc_set_injected_quantity(void * p_inst, const uint8_t quantity);

void adc_configure_regular_channel(void * p_inst, const uint8_t rank, const hal::AdcChannelConfig & cfg);

void adc_configure_injected_channel(void * p_inst, const uint8_t rank, const hal::AdcChannelConfig & cfg);


void adc_enable_auto_inject(void * p_inst, const Enable en);

void adc_enable_dma(void * p_inst, const Enable en);

void adc_enable_singleshot(void * p_inst, const Enable en);

void adc_enable_scan(void * p_inst, const Enable en);

void adc_enable_temp_vref(void * p_inst, const Enable en);


void adc_set_mode(void * p_inst, const hal::AdcMode mode);

void adc_set_pga(void * p_inst, const hal::AdcPga pga);

void adc_enable_continous(void * p_inst, const Enable en);

void adc_enable_right_align(void * p_inst, const Enable en);

void adc_cmd(void * p_inst, Enable en);

void adc_enable_buffer(void * p_inst, Enable en);


#if 0
void adc_enable_regular_discontinuous(void * p_inst, const Enable en);

void adc_set_regular_discontinuous_count(void * p_inst, const uint8_t count);

void adc_enable_injected_discontinuous(void * p_inst, const Enable en);

void adc_enable_awd(void * p_inst, const hal::AdcAnalogWatchdog awd);

void adc_set_awd_thresholds(void * p_inst, const uint16_t high, const uint16_t low);

void adc_set_awd_channel(void * p_inst, const hal::AdcChannelSelection ch);


void adc_start_calibration(void * p_inst);

void adc_reset_calibration(void * p_inst);

bool adc_get_calibration_status(const void * p_inst);

bool adc_get_reset_calibration_status(const void * p_inst);


void adc_enable_it(void * p_inst, const hal::AdcIT it, const Enable en);

bool adc_get_it_status(const void * p_inst, const hal::AdcIT it);

void adc_clear_it(void * p_inst, const hal::AdcIT it);


bool adc_get_flag_status(const void * p_inst, const hal::AdcFlag flag);

void adc_clear_flag(void * p_inst, const hal::AdcFlag flag);


void adc_software_start(void * p_inst);

void adc_software_start_injected(void * p_inst);

bool adc_get_software_start_status(const void * p_inst);
#endif


}