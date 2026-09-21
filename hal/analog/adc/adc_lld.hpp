#include "core/constants/enums.hpp"
#include "adc_primitive.hpp"
#include "core/utils/nth.hpp"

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
    set(const hal::AdcChannelSelection ch_sel, const hal::AdcSampleCycles sample_cycles){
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

void adc_configure_ctrl1(void * p_inst, const hal::AdcCtrl1Flags flags);

void adc_configure_ctrl2(void * p_inst, const hal::AdcCtrl2Flags flags);

hal::AdcStatrFlags adc_get_status_flag(void * p_inst);

hal::AdcStatrFlags adc_get_interrupt_flag(void * p_inst);

void adc_enable_interrupts(void * p_inst, hal::AdcStatrFlags flags);

void adc_clear_status_flag(void * p_inst, hal::AdcStatrFlags flags);

void adc_set_regular_trigger(void * p_inst, const hal::AdcRegularTrigger trigger);

void adc_set_injected_trigger(void * p_inst, const hal::AdcInjectedTrigger trigger);

void adc_configure_sampling(void * p_inst, const AdcSamplingConfig conf);

void adc_configure_injected_sequence(void * p_inst, const AdcInjectedSequence seq);

void adc_configure_regular_sequence(void * p_inst, const AdcRegularSequence seq);

void adc_enable_auto_inject(void * p_inst, const Enable en);

void adc_enable_dma(void * p_inst, const Enable en);

void adc_enable_singleshot(void * p_inst, const Enable en);

void adc_enable_scan(void * p_inst, const Enable en);

void adc_enable_temp_vref(void * p_inst, const Enable en);


void adc_set_mode(void * p_inst, const hal::AdcDualMode mode);

void adc_set_pga(void * p_inst, const hal::AdcPga pga);

void adc_enable_continous(void * p_inst, const Enable en);

void adc_enable_right_align(void * p_inst, const Enable en);

void adc_cmd(void * p_inst, Enable en);

void adc_enable_buffer(void * p_inst, Enable en);


// void adc_enable_awd(void * p_inst, const hal::AdcAnalogWatchdog awd);

// low:[0, 2^12 - 1)
// high:[0, 2^12 - 1)
void adc_set_awd_thresholds(void * p_inst, const uint16_t low, const uint16_t high);

void adc_set_awd_dedicated_channel(void * p_inst, const hal::AdcChannelSelection ch);

void adc_start_calibration(void * p_inst);

void adc_reset_calibration(void * p_inst);

bool adc_get_calibration_status(void * p_inst);

bool adc_get_calibration_reset_status(void * p_inst);

[[nodiscard]] uint32_t adc_get_regular_conversion_value(void * p_inst);

// datasheet@page153 规则组通道的数据寄存器 ADC_RDATAR 保存的是实际转换的 12 位数字值；而注入组通道的数据寄
// 存器 ADC_IDATARx 是实际转换的数据减去 ADC_IOFRx 寄存器的定义的偏移量后写入的值，会存在正负
// 情况，所以有符号位（SIGNB）。
// rank:[0, 4)
[[nodiscard]] int32_t adc_get_injected_conversion_value(void * p_inst, const Nth rank);

[[nodiscard]] std::array<int32_t, 4> adc_get_injected_conversion_values(void * p_inst);

// 这个值定义了用于从原始转换数据中减去的数值。
// rank:[0, 4)
// offset:[0, 2^12 - 1)
void adc_set_injected_conversion_offset(void * p_inst, const Nth rank, const uint16_t offset);

void adc_software_start_regular_conversion(void * p_inst);

void adc_software_start_injected_conversion(void * p_inst);

void adc_enable_regular_burst(void * p_inst, const Enable en);

void adc_set_regular_burst_count(void * p_inst, const uint8_t count);

void adc_enable_injected_burst(void * p_inst, const Enable en);

#if 0



void adc_enable_it(void * p_inst, const hal::AdcIT it, const Enable en);

bool adc_get_it_status(const void * p_inst, const hal::AdcIT it);

void adc_clear_it(void * p_inst, const hal::AdcIT it);


bool adc_get_flag_status(const void * p_inst, const hal::AdcFlag flag);

void adc_clear_flag(void * p_inst, const hal::AdcFlag flag);


void adc_software_start(void * p_inst);

void adc_software_start_injected_conversion(void * p_inst);

bool adc_get_software_start_status(const void * p_inst);
#endif


}