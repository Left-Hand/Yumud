#pragma once

#include "core/math/fixed/fixed.hpp"
#include "core/utils/strong_flag.hpp"
#include "bitset"

namespace ymd::hal::adc{

enum class [[nodiscard]] ChannelSelection:uint8_t{
    #if defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
        || defined(CH32V30x_D8) || defined(CH32V30x_D8C) 
    CH0 = 0, 
    CH1, 
    CH2, 
    CH3, 
    CH4, 
    CH5, 
    CH6, 
    CH7, 
    CH8, 
    CH9, 
    CH10, 
    CH11, 
    CH12, 
    CH13, 
    CH14, 
    CH15, 
    TEMP, 
    VREF
    #endif

    #if defined(CH32L103)
    CH0 = 0, 
    CH1, 
    CH2, 
    CH3, 
    CH4, 
    CH5, 
    CH6, 
    CH7, 
    CH8, 
    CH9, 
    CH16 = 16, 
    CH17 = 17, 
    CH18 = 18,
    TEMP = CH16, 
    VREF = CH17, 
    HALF_VDDA  = CH18
    #endif
};

enum class [[nodiscard]] DualMode:uint8_t{
    #if defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
        || defined(CH32V30x_D8) || defined(CH32V30x_D8C) || defined(CH32L103)
    Independent                       	= 0b0000,
    RegInjecSimult                      = 0b0001,
    RegSimult_AlterTrig                	= 0b0010,
    InjecSimult_FastInterl             	= 0b0011,
    InjecSimult_SlowInterl             	= 0b0100,
    InjecSimult                        	= 0b0101,
    RegSimult                          	= 0b0110,
    FastInterl                         	= 0b0111,
    SlowInterl                         	= 0b1000,
    AlterTrig                          	= 0b1001
    #endif
};

enum class [[nodiscard]] Error:uint8_t{
    None,
    Overrun,
    Watchdog,
    InjectedWatchdog,
    JQOverrun,
    Other
};

enum class [[nodiscard]] SampleCycles:uint8_t{
    #if defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
        || defined(CH32V30x_D8) || defined(CH32V30x_D8C) 
    T1_5   = 0b000,
    T7_5   = 0b001,
    T13_5  = 0b010,
    T28_5  = 0b011,
    T41_5  = 0b100,
    T55_5  = 0b101,
    T71_5  = 0b110,
    T239_5 = 0b111
    #endif

    #if defined(CH32L103)
    T1_5   = 0b000,
    T7_5   = 0b001,
    T13_5  = 0b010,
    T28_5  = 0b011,
    T41_5  = 0b100,
    T55_5  = 0b101,
    T71_5  = 0b110,
    T239_5 = 0b111
    #endif

    #if defined(CH32M030) 
    T5_5   = 0b000,
    T11_5   = 0b001,
    T23_5  = 0b010,
    T59_5  = 0b011,
    #endif
};

enum class [[nodiscard]] Pga:uint8_t{
    #if defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
        || defined(CH32V30x_D8) || defined(CH32V30x_D8C) || defined(CH32L103)
    X1 = 0b00, 
    X4 = 0b01, 
    X16 = 0b10, 
    X64 = 0b11
    #endif
};

enum class [[nodiscard]] RegularTrigger:uint8_t{
    #if defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
        || defined(CH32V30x_D8) || defined(CH32V30x_D8C) || defined(CH32L103)
    T1CC1 = 0b000, 
    T1CC2 = 0b001, 
    T1CC3 = 0b010, 
    T2CC2 = 0b011, 
    T3TRGO = 0b100, 
    T4CC4 = 0b101, 
    EXTI11_T8TRGO = 0b110, 
    Software = 0b111
    #endif

    #if defined(CH32M030) 
    Software = 0b0000,
    // nothing 0b0001
    T1CC4 = 0b0010,
    T1CC5 = 0b0011,
    T2CC2 = 0b0100,
    T2CC3 = 0b0101,
    T2CC4 = 0b0110,
    T3CC1 = 0b0111,
    T3CC2 = 0b1000,
    PA14_PB6_EV = 0b1001,
    T1CC4_T1CC5 = 0b1010,
    #endif
};

enum class [[nodiscard]] InjectedTrigger:uint8_t{
    #if defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
    || defined(CH32V30x_D8) || defined(CH32V30x_D8C) || defined(CH32L103)
    T1TRGO = 0b000, 
    T1CC4 = 0b001, 
    T2TRGO = 0b010, 
    T2CC1 = 0b011, 
    T3CC4 = 0b100, 
    T4TRGO = 0b101, 
    EXTI15_T8CC4 = 0b110, 
    Software = 0b111
    #endif

    #if defined(CH32M030)
    T1CC4 = 0b0001,
    T1CC5 = 0b0010,
    T2CC1 = 0b0011,
    T2CC2 = 0b0100,
    T2CC3 = 0b0101,
    T2CC4 = 0b0110,
    T3CC1 = 0b0111,
    T3CC2 = 0b1000,
    T1CC4_T1CC5 = 0b1001,
    PA14_PB6_EV = 0b1010,
    #endif
};


enum class [[nodiscard]] IT:uint16_t{
    EOC = 0x0220,
    JEOC = 0x0480,
    AWD = 0x0140
};

enum class [[nodiscard]] Flag:uint8_t{
    AWD   = 0x01,
    EOC   = 0x02,
    JEOC  = 0x04,
    JSTRT = 0x08,
    STRT  = 0x10
};


enum class [[nodiscard]] Event:uint8_t{
    EndOfConversion,
    EndOfInjectedConversion,
    AnalogWatchdog
};

struct [[nodiscard]] ChannelConfig final{
    ChannelSelection ch_sel;
    SampleCycles sample_cycles;
};

}

namespace ymd::hal{
using AdcChannelSelection = adc::ChannelSelection;
using AdcDualMode = adc::DualMode;
using AdcError = adc::Error;
using AdcSampleCycles = adc::SampleCycles;
using AdcPga = adc::Pga;
using AdcRegularTrigger = adc::RegularTrigger;
using AdcInjectedTrigger = adc::InjectedTrigger;
using AdcIT = adc::IT;
using AdcFlag = adc::Flag;
using AdcEvent = adc::Event;
using AdcChannelConfig = adc::ChannelConfig;

#if  defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
    || defined(CH32V30x_D8) || defined(CH32V30x_D8C)
static constexpr size_t ADC_REGULAR_CHANNELS_COUNT = 16;
static constexpr size_t ADC_INJECTED_CHANNELS_COUNT = 4;
#endif

#if defined(CH32L103)
static constexpr size_t ADC_REGULAR_CHANNELS_COUNT = 13;
static constexpr size_t ADC_INJECTED_CHANNELS_COUNT = 4;
#endif

struct [[nodiscard]] AdcStatrFlags:public StrongFlag32Base<AdcStatrFlags>{
    using Super = StrongFlag32Base<AdcStatrFlags>;

    static constexpr auto AWD = Super{1u << 0};
    static constexpr auto EOC = Super{1u << 1};
    static constexpr auto JEOC = Super{1u << 2};
    static constexpr auto JSTRT = Super{1u << 3};
    static constexpr auto STRT = Super{1u << 4};

    constexpr bool analog_watchdog() const {return bool(*this & AWD);}
    constexpr bool regular_conv_finished() const {return bool(*this & EOC);}
    constexpr bool injected_conv_finished() const {return bool(*this & JEOC);}
    constexpr bool regular_conv_started() const {return bool(*this & STRT);}
    constexpr bool injected_conv_started() const {return bool(*this & JSTRT);}
};


static constexpr auto ADC_INT_FLAG_ANALOG_WATCHDOG = AdcStatrFlags::zero() | AdcStatrFlags::AWD;
static constexpr auto ADC_INT_FLAG_REGULAR_CONV_FINISHED = AdcStatrFlags::zero() | AdcStatrFlags::EOC;
static constexpr auto ADC_INT_FLAG_INJECTED_CONV_FINISHED = AdcStatrFlags::zero() | AdcStatrFlags::JEOC;
static constexpr auto ADC_INT_FLAG_ALL = 
    ADC_INT_FLAG_ANALOG_WATCHDOG
    | ADC_INT_FLAG_REGULAR_CONV_FINISHED
    | ADC_INT_FLAG_INJECTED_CONV_FINISHED
;

struct [[nodiscard]] AdcCtrl1Flags:public StrongFlag32Base<AdcCtrl1Flags>{
    using Super = StrongFlag32Base<AdcCtrl1Flags>;
    // 转换结束（规则或注入通道组）中断使能位
    static constexpr auto EOCIE = Super{1u << 5};

    // 模拟看门狗中断使能位
    static constexpr auto AWDIE = Super{1u << 6};
    
    // 注入通道组转换结束中断使能位
    static constexpr auto JEOCIE = Super{1u << 7};
    
    // 扫描模式使能位
    static constexpr auto SCAN = Super{1u << 8};
    
    // 扫描模式下，在单一通道上使用模拟看门狗使能位
    static constexpr auto AWDSGL = Super{1u << 9};

    // 在规则组通道转换完之后，注入组通道被自动转换
    // 注：此模式需要禁止注入通道的外部触发功能
    static constexpr auto JAUTO = Super{1u << 10};
    
    // 规则通道上的间断模式使能位
    // 每次启动事件，执行一个短序列的通道数量转换
    // note:此位不能和SCAN共存
    static constexpr auto DISCEN = Super{1u << 11};
    
    // 注入通道上的间断模式使能位
    static constexpr auto JDISCEN = Super{1u << 12};

    // 在注入通道上模拟看门狗功能使能位
    static constexpr auto JAWDEN = Super{1u << 22};

    // 在规则通道上模拟看门狗功能使能位
    static constexpr auto AWDEN = Super{1u << 23};

    // TKEY模块使能控制，包括TKEY_F和TKEY_V单元
    static constexpr auto TKEN = Super{1u << 24};

    // TKEY模块充电电流配置
    // 0：充电电流为35μA 
    // 1：充电电流减半
    static constexpr auto TKITUNE = Super{1u << 25};
    
    // ADC BUFFER使能
    static constexpr auto BUFEN = Super{1u << 26};


    constexpr AdcCtrl1Flags set_awd_dedicated_channel(const AdcChannelSelection chsel) const {
        auto self = *this;
        self.bits &= ~(1u << 5);
        self.bits |= (uint32_t(chsel) << 0u);
        return self;
    }

    constexpr AdcCtrl1Flags set_disc_num(const size_t num) const {
        auto self = *this;
        if(num == 0) return self;
        if(num > 8) return self;
        self.bits |= ((num - 1) << 13u);
        return self;
    }

    
    constexpr AdcCtrl1Flags set_pga(hal::AdcPga pga) const {
        static constexpr size_t PGA_SHIFTS = 27;
        static constexpr size_t PGA_MASK = 0b11 << PGA_SHIFTS;
        auto self = *this;
        self.bits &= ~PGA_MASK;
        self.bits |= (uint32_t(pga) << PGA_SHIFTS);
        return self;
    }

    constexpr AdcCtrl1Flags set_dualmode(hal::AdcDualMode dualmode){
        static constexpr size_t SHIFTS = 16;
        static constexpr size_t MASK = 0b1111 << SHIFTS;
        auto self = *this;
        self.bits &= ~MASK;
        self.bits |= (uint32_t(dualmode) << SHIFTS);
        return self;
    }
};

struct [[nodiscard]] AdcCtrl2Flags:public StrongFlag32Base<AdcCtrl2Flags>{
    using Super = StrongFlag32Base<AdcCtrl2Flags>;

    // 开/关 A/D 转换器
    // 当该位为 0 时，写入 1 将把 ADC 从断电模式下唤醒；
    // 当该位为 1 时，写入 1 将启动转换，如果还有其他任
    // 意位发生变化，则不会启动新的转换。
    static constexpr auto ADON = Super{1u << 0};

    // 连续转换使能
    // note:连续转换会压倒SCAN，DISC等标志位，使得adc无休持续转换
    static constexpr auto CONT = Super{1u << 1};

    // A/D 校准，该位由软件置位，校准结束时由硬件清 0
    static constexpr auto CAL = Super{1u << 2};
    
    // 复位校准，此位由软件置位，复位完成后由硬件清 0：
    static constexpr auto RSTCAL = Super{1u << 3};
    
    static constexpr auto DMAEN = Super{1u << 8};

    static constexpr auto LEFT_ALIGN = Super{1u << 11};


    
    constexpr AdcCtrl2Flags set_injected_trigger(hal::AdcInjectedTrigger trigger) const {
        static constexpr size_t JEXTSEL_SHIFTS = 12;
        static constexpr size_t JEXTSEL_MASK = 0b111 << JEXTSEL_SHIFTS;
        auto self = *this;
        self.bits &= ~JEXTSEL_MASK;
        self.bits |= (uint32_t(trigger) << JEXTSEL_SHIFTS);
        return self;
    }

    // 注入通道的外部触发转换模式使能
    static constexpr auto JEXTTRIG = Super{1u << 15};

    constexpr AdcCtrl2Flags set_regular_trigger(hal::AdcRegularTrigger trigger) const {
        static constexpr size_t EXTSEL_SHIFTS = 17;
        static constexpr size_t EXTSEL_MASK = 0b111 << EXTSEL_SHIFTS;
        auto self = *this;
        self.bits &= ~EXTSEL_MASK;
        self.bits |= (uint32_t(trigger) << EXTSEL_SHIFTS);
        return self;
    }

    
    // 规则通道的外部触发转换模式使能
    static constexpr auto EXTTRIG = Super{1u << 20};


    // 启动一个注入通道转换，需要设置软件触发
    static constexpr auto JSWSTART = Super{1u << 21};

    // 启动一个规则通道转换，需要设置软件触发
    static constexpr auto SWSTART = Super{1u << 22};
    
    // 温度传感器和内部电压（VREFINT）通道使能位
    static constexpr auto TSVREFE = Super{1u << 23};

};

static constexpr auto ADC_CTL_AWD_DISABLED = AdcCtrl1Flags::zero();
static constexpr auto ADC_CTL_AWD_ALL_INJECTED = AdcCtrl1Flags::zero() | AdcCtrl1Flags::JAWDEN;
static constexpr auto ADC_CTL_AWD_ALL_REGULAR = AdcCtrl1Flags::zero() | AdcCtrl1Flags::AWDEN;

static constexpr auto ADC_CTL_AWD_DEDICATED_INJECTED = AdcCtrl1Flags::zero() 
    | AdcCtrl1Flags::AWDEN | AdcCtrl1Flags::AWDSGL;

static constexpr auto ADC_CTL_AWD_DEDICATED_REGULAR = AdcCtrl1Flags::zero() 
    | AdcCtrl1Flags::AWDEN | AdcCtrl1Flags::AWDSGL;

static constexpr auto ADC_CTL_DISC_SHORTSEQ = AdcCtrl1Flags::DISCEN;

#if defined(CH32L103)
struct [[nodiscard]] AdcCfgFlags:public StrongFlag32Base<AdcCfgFlags>{
    using Super = StrongFlag32Base<AdcCfgFlags>;

    //模拟看门狗复位使能位
    static constexpr auto AWDRST_EN = Super{1u << 4};

    // ADC 低功耗模式控制位
    // 0：低功耗模式，vcmbuffer 和比较器功耗较低，适用
    // 于 1M 及以下采样率；
    // 1：vcmbuffer 和比较器功耗较高，适用于 1M 及以上采
    // 样率。
    static constexpr auto LOW_POWER = Super{1u << 5};
    
    // ADC FIFO 使能，高电平有效。
    static constexpr auto FIFO_EN = Super{1u << 6};
    
    // ADC 时钟占空比控制位
    // 0：输入时钟不做处理；
    // 1：将 ADC 时钟的高电平延长 4ns，周期不变
    static constexpr auto ADC_DUTY_BIGGER = Super{1u << 7};

    // TOUCHKEY 多路屏蔽使能，高电平有效
    static constexpr auto TKEY_DRV_EN = Super{1u << 8};
    


    // ADC BUFFER 失调校准控制位，其中最高位选择失调校
    // 准极性正负，[2:0]控制校准档位
    constexpr AdcCfgFlags set_buffer_trim(const int32_t trim) const {
        static constexpr size_t BUFTRIM_SHIFTS = 0;
        static constexpr size_t BUFTRIM_MASK = 0b1111 << BUFTRIM_SHIFTS;
        auto self = *this;
        self.bits &= ~BUFTRIM_MASK;
        if(trim < 0){
            self.bits |= 0b1000;
            self.bits |= -trim;
        }else{
            self.bits |= trim;
        }
        return self;
    }

    static constexpr size_t ADC_TKEY_NUM = 10;
    constexpr AdcCfgFlags set_touchkey_outen(const std::bitset<ADC_TKEY_NUM> gate) const {
        static constexpr size_t TKEY_DRV_OUTEN_SHIFTS = 0;
        static constexpr size_t TKEY_DRV_OUTEN_MASK = ((1u << ADC_TKEY_NUM) - 1) << TKEY_DRV_OUTEN_SHIFTS;

        auto self = *this;
        self.bits &= ~TKEY_DRV_OUTEN_MASK;
        self.bits |= gate.to_ulong();
        return self;
    }
};

#endif

}
