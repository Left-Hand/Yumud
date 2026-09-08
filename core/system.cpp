#include "system.hpp"

#include "core/platform.hpp"
#include "core/sdk.hpp"
#include "core/arch.hpp"

#include "hal/sysmisc/crc/crc.hpp"
#include "hal/timer/hw_singleton.hpp"

#include "core/clock/clock.hpp"
#include "core/math_defs.hpp"
#include "core/debug/debug.hpp"
#include "core/string/view/string_view.hpp"

#ifdef N32G45X
#define M_RCC_CONFIGER RCC_ConfigHclk
#else
#define M_RCC_CONFIGER RCC_HCLKConfig
#endif

#ifdef N32G45X
#define M_PCLK1_CONFIGER RCC_ConfigPclk1
#else
#define M_PCLK1_CONFIGER RCC_PCLK1Config
#endif

#ifdef N32G45X
#define M_PCLK2_CONFIGER RCC_ConfigPclk2
#else
#define M_PCLK2_CONFIGER RCC_PCLK2Config
#endif

#ifdef N32G45X
#define M_CLOCK_TYPEDEF RCC_ClocksType
#else
#define M_CLOCK_TYPEDEF RCC_ClocksTypeDef
#endif

#ifdef N32G45X
#define M_RCC_CLK_GETTER RCC_GetClocksFreqValue
#else
#define M_RCC_CLK_GETTER RCC_GetClocksFreq
#endif

using namespace ymd;

extern "C"{
__attribute__((used, externally_visible))
void abort(){
    sys::abort();
}
}

void sys::preinit(){
    #ifdef N32G45X
    RCC_ConfigPclk1(RCC_HCLK_DIV1);
    RCC_ConfigPclk2(RCC_HCLK_DIV1);

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    systick_Init();

    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA | RCC_APB2_PERIPH_GPIOB | RCC_APB2_PERIPH_AFIO, ENABLE);

    #ifdef GPIOD_PRESENT
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE );
    GPIO_PinRemapConfig(GPIO_Remap_PD01, ENABLE);
    #endif
    PWR_BackupAccessEnable(ENABLE);
    // RCC_LSEConfig(RCC_LSE_DISABLE);
    //TODO
    BKP_TPEnable(DISABLE);
    PWR_BackupAccessEnable(DISABLE);
    #elif defined(CH32V20X)
    RCC_PCLK1Config(RCC_HCLK_Div1);
    RCC_PCLK2Config(RCC_HCLK_Div1);
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    Systick_Init();

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);

    #ifdef GPIOD_PRESENT
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);

    //invalid for ch32v307vct6
    GPIO_PinRemapConfig(GPIO_Remap_PD01, ENABLE);
    #endif

    #ifdef GPIOE_PRESENT
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);
    #endif
    PWR_BackupAccessCmd( ENABLE );
    RCC_LSEConfig( RCC_LSE_OFF );
    BKP_TamperPinCmd(DISABLE);
    PWR_BackupAccessCmd(DISABLE);
    #elif defined(CH32V30X)
    RCC_PCLK1Config(RCC_HCLK_Div1);
    RCC_PCLK2Config(RCC_HCLK_Div1);
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);

    Systick_Init();

    GPIO_PinRemapConfig(GPIO_Remap_PD01, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE );
    PWR_BackupAccessCmd( ENABLE );
    RCC_LSEConfig( RCC_LSE_OFF );
    BKP_TamperPinCmd(DISABLE);
    PWR_BackupAccessCmd(DISABLE);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE | RCC_APB2Periph_GPIOD, ENABLE);
    #endif
}

void sys::reset(){
    __disable_irq();
    __disable_irq();
    NVIC_SystemReset();
    while(true){
        __nop;
    }
}

uint64_t sys::chip::get_chip_id(){
    const uint32_t chip_id[2] = {
        *(volatile uint32_t *)0x1FFFF7E8,
        *(volatile uint32_t *)0x1FFFF7EC
    };
    return ((uint64_t)chip_id[1] << 32) | chip_id[0];
}

uint32_t sys::chip::get_flash_size(){
    const uint32_t chip_flash_size = operator""_KB(*(volatile uint16_t *)0x1FFFF7E0);
    return chip_flash_size;
}

uint32_t sys::chip::get_chip_id_crc(){
    const uint32_t chip_id_crc = [&](){
        hal::crc.init();
        hal::crc.clear();
        uint64_t chip_id = get_chip_id();
        return hal::crc.update({(uint32_t)chip_id, (uint32_t)(chip_id >> 32)});
    }();
    
    return chip_id_crc;
}

uint64_t sys::chip::get_mac_address(){
    uint64_t ret = 0;
    #ifdef CHIP_HAS_RF
    FLASH_GetMACAddress(reinterpret_cast<uint8_t *>(&ret));
    #endif
    return ret;
}


#ifdef N32G45X
#define M_RCC_SYSCLK(inst) inst.sysclkFreq;
#define M_RCC_HCLK(inst) inst.HclkFreq;
#define M_RCC_PCLK1(inst) inst.Pclk1Freq;
#define M_RCC_PCLK2(inst) inst.Pclk2Freq;
#define M_RCC_ADCPLL(inst) inst.AdcPllClkFreq;
#define M_RCC_ADCHCLK(inst) inst.AdcHClkFreq;

#else
#define M_RCC_SYSCLK(inst) inst.SYSCLK_Frequency;
#define M_RCC_HCLK(inst) inst.HCLK_Frequency;
#define M_RCC_PCLK1(inst) inst.PCLK1_Frequency;
#define M_RCC_PCLK2(inst) inst.PCLK2_Frequency;
#define M_RCC_ADC_CLK(inst) inst.ADCCLK_Frequency;
#endif



uint32_t sys::clock::get_sys_clk_freq(){
    M_CLOCK_TYPEDEF RCC_CLK;
    M_RCC_CLK_GETTER(&RCC_CLK);
    return M_RCC_SYSCLK(RCC_CLK);
}


uint32_t sys::clock::get_apb1_clk_freq(){
    M_CLOCK_TYPEDEF RCC_CLK;
    M_RCC_CLK_GETTER(&RCC_CLK);
    return M_RCC_PCLK1(RCC_CLK);
}

uint32_t sys::clock::get_apb2_clk_freq(){
    M_CLOCK_TYPEDEF RCC_CLK;
    M_RCC_CLK_GETTER(&RCC_CLK);
    return M_RCC_PCLK2(RCC_CLK);
}

uint32_t sys::clock::get_ahb_clk_freq(){
    M_CLOCK_TYPEDEF RCC_CLK;
    M_RCC_CLK_GETTER(&RCC_CLK);
    return M_RCC_HCLK(RCC_CLK);
}


[[nodiscard]] __attribute__((always_inline)) constexpr 
uint32_t NEXT_POWER_OF_2(const uint32_t x) {
    return ((x == 0) ? 1 : (1 << (32 - __builtin_clz(x - 1))));
}

[[nodiscard]] __attribute__((always_inline)) constexpr 
uint32_t PREV_POWER_OF_2(const uint32_t x) {
    return (1 << (31 - __builtin_clz(x)));
}




void sys::clock::set_ahb_div(const uint8_t _div){

    uint8_t div = NEXT_POWER_OF_2(_div);
    switch(div){
        case 1:
            M_RCC_CONFIGER(RCC_SYSCLK_Div1);
            return;
        case 2:
            M_RCC_CONFIGER(RCC_SYSCLK_Div2);
            return;
    }
    //should not reach here
    __builtin_trap();

}

void sys::clock::set_apb1_div(const uint8_t _div){
    uint8_t div = NEXT_POWER_OF_2(_div);
    switch(div){
        case 1:
            M_PCLK1_CONFIGER(RCC_HCLK_Div1);
            return;
        case 2:
            M_PCLK1_CONFIGER(RCC_HCLK_Div2);
            return;
        case 4:
            M_PCLK1_CONFIGER(RCC_HCLK_Div4);
            return;
        case 8:
            M_PCLK1_CONFIGER(RCC_HCLK_Div8);
            return;
        case 16:
            M_PCLK1_CONFIGER(RCC_HCLK_Div16);
            return;
    }
    //should not reach here
    __builtin_trap();
}

void sys::clock::set_apb2_div(const uint8_t _div){

    uint8_t div = NEXT_POWER_OF_2(_div);
    switch(div){
        case 1:
            M_PCLK2_CONFIGER(RCC_HCLK_Div1);
            return;
        case 2:
            M_PCLK2_CONFIGER(RCC_HCLK_Div2);
            return;
        case 4:
            M_PCLK2_CONFIGER(RCC_HCLK_Div4);
            return;
        case 8:
            M_PCLK2_CONFIGER(RCC_HCLK_Div8);
            return;
        case 16:
            M_PCLK2_CONFIGER(RCC_HCLK_Div16);
            return;
    }
    //should not reach here
    __builtin_trap();
}

uint32_t sys::chip::get_dev_id(){
    return DBGMCU_GetDEVID();
}

uint32_t sys::chip::get_rev_id(){
    return DBGMCU_GetREVID();
}


void sys::clock::set_ahb_clk_freq(const uint32_t freq){
    set_ahb_div(get_ahb_clk_freq() / freq);
}

void sys::clock::set_apb1_clk_freq(const uint32_t freq){
    set_apb1_div(get_apb1_clk_freq() / freq);
}

void sys::clock::set_apb2_clk_freq(const uint32_t freq){
    set_apb2_div(get_apb2_clk_freq() / freq);
}


bool sys::exception::is_interrupt_pending(){
    #ifdef ARCH_QKV4
    return arch::riscv::qkv4c::is_interrupt_pending();
    #else
    #error "not supported yet"
    #endif
}

bool sys::exception::is_interrupt_acting(){
    #ifdef ARCH_QKV4
    return arch::riscv::qkv4c::is_intrrupt_acting();
    #else
    #error "not supported yet"
    #endif
}

uint8_t sys::exception::get_interrupt_depth(){
    #ifdef ARCH_QKV4
    return arch::riscv::qkv4c::get_interrupt_depth();
    #else
    #error "not supported yet"
    #endif
}

void sys::exception::disable_interrupt(){
    __disable_irq();
}

void sys::exception::enable_interrupt(){
    __enable_irq();
}

// 定义宏：读取寄存器的值
#define READ_REGISTER(reg) ({ \
    uint32_t ret; \
    __asm__ volatile ( \
        "mv %0, " #reg "\n" \
        : "=r" (ret) \
    ); \
    ret; \
})

// 定义宏：读取CSR寄存器的值
#define READ_CSR(csr) ({ \
    uint32_t ret; \
    __asm__ volatile ( \
        "csrr %0, " #csr "\n" \
        : "=r" (ret) \
    ); \
    ret; \
})

void sys::dump() {
    // 使用宏读取寄存器的值
    const uint32_t cpu_x1 = READ_REGISTER(x1);
    const uint32_t cpu_x3 = READ_REGISTER(x3);
    const uint32_t cpu_mstatus = READ_CSR(mstatus);

    // 打印寄存器值
    DEBUG_PRINTLN(
        "system exited, reg dump:",
        "mstatus: ", cpu_mstatus,
        "x1: ", cpu_x1,
        "x3: ", cpu_x3
    );
}

//跳闸 第一时间关闭功率输出
void sys::trip(){
    #ifdef TIM1_PRESENT
    hal::timer1.deinit();
    #endif
    #ifdef TIM2_PRESENT
    hal::timer2.deinit();
    #endif
    #ifdef TIM3_PRESENT
    hal::timer3.deinit();
    #endif
    #ifdef TIM4_PRESENT
    hal::timer4.deinit();
    #endif

    #ifdef TIM5_PRESENT
    hal::timer5.deinit();
    #endif
    #ifdef TIM6_PRESENT
    hal::timer6.deinit();
    #endif
    #ifdef TIM7_PRESENT
    hal::timer7.deinit();
    #endif
    #ifdef TIM8_PRESENT
    hal::timer8.deinit();
    #endif

    #ifdef TIM9_PRESENT
    hal::timer9.deinit();
    #endif
    #ifdef TIM10_PRESENT
    hal::timer10.deinit();
    #endif
}


namespace{

using cstr_t = const char *;

static constexpr cstr_t _unwrap_str_or(cstr_t __restrict str, cstr_t __restrict or_str){
    return str != nullptr ? str : or_str;
}

static constexpr cstr_t _str_or_unknown(cstr_t str){
    return _unwrap_str_or(str, "unknown");
}

static constexpr cstr_t _str_or_null(cstr_t str){
    return _unwrap_str_or(str, "null");
}
}


//关闭所有外设
void sys::abort(const AbortInfo & info){
    sys::trip();


    __disable_irq();
    __disable_irq();

    DEBUGGER
        .build_config()
        .set_splitter('\0')
        .finalize();

    DEBUG_PRINTLN("\r\nsystem aborted");
    DEBUG_PRINTLN("-----------");

    DEBUG_PRINTS("file name:", _str_or_unknown(info.file_name));

    // DEBUG_PRINT("function name:", _str_or_unknown(info.function_name), 
    //     '(', info.line, ':', info.column, ')', DEBUGGER.endl());

    if(info.function_name) {
        DEBUG_PRINTLN("function name:", info.function_name, 
            '(', info.line, ':', info.column, ')'
        );
    }else{
        DEBUG_PRINTLN("function name:", _str_or_unknown(nullptr));
    }

    DEBUG_PRINTS("reason:", _str_or_unknown(info.reason));

    const auto & arguments = info.arguments;
    const auto flag = arguments.flag;
    DEBUG_PRINTS("flag:", std::hex, flag.to_u32());

    auto print_arg = [&](
        cstr_t prefix_str, 
        const AbortInfo::Arguments::ArgDescr arg_descr, 
        const void * arg
    ){
        DEBUG_PRINT(prefix_str);
        do{
            if(arg_descr.is_cstr()) {
                DEBUG_PRINTS((_str_or_null(reinterpret_cast<cstr_t>(arg))));
                return;
            }
        }while(false);

        DEBUG_PRINTS("unspecified");
    };

    print_arg("arg1:", flag.arg_descr<1>(), arguments.arg1);
    print_arg("arg2:", flag.arg_descr<2>(), arguments.arg2);

    DEBUG_PRINTLN("-----------");


    RCC_DeInit();
    while(true);
}

void sys::jumpto(const uint32_t addr){
    #if defined(__riscv)
    __asm__ volatile (
        "jmp %0"
        :
        : "r" (addr)
        : "memory"
    );
    #else
    #error "not supported yet"
    #endif
    __builtin_unreachable();
}