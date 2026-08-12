#include "rcc_lld.hpp"
#include "core/sdk.hpp"
#include <cstddef>

namespace ymd::lld{

#if defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
    || defined(CH32V30x_D8) || defined(CH32V30x_D8C) || defined(CH32L103)
static constexpr size_t AHB_PCENR_OFFSET = 0x14;
static constexpr size_t APB1_PCENR_OFFSET = 0x1c;
static constexpr size_t APB2_PCENR_OFFSET = 0x18;
static constexpr size_t APB1_PRST_OFFSET = 0x10;
static constexpr size_t APB2_PRST_OFFSET = 0x0c;
#endif

#define DEF_REGPROXY(offset) ((volatile uint32_t *)(reinterpret_cast<uintptr_t>(RCC) + offset))
#define DEF_REGPROXY_AHB_EN  DEF_REGPROXY(AHB_PCENR_OFFSET)
#define DEF_REGPROXY_APB1_EN DEF_REGPROXY(APB1_PCENR_OFFSET)
#define DEF_REGPROXY_APB2_EN DEF_REGPROXY(APB2_PCENR_OFFSET)

#define DEF_REGPROXY_APB1_RST DEF_REGPROXY(APB1_PRST_OFFSET)
#define DEF_REGPROXY_APB2_RST DEF_REGPROXY(APB2_PRST_OFFSET)

void rcc_enable_periph(RccAhbPeriphFlags flag){
    *DEF_REGPROXY_AHB_EN |= flag.bits;
}


void rcc_enable_periph(RccApb1PeriphFlags flag){
    *DEF_REGPROXY_APB1_EN |= flag.bits;
}


void rcc_enable_periph(RccApb2PeriphFlags flag){
    *DEF_REGPROXY_APB2_EN |= flag.bits;
}


void rcc_disable_periph(RccAhbPeriphFlags flag){
    *DEF_REGPROXY_AHB_EN &= uint32_t(~flag.bits);
}


void rcc_disable_periph(RccApb1PeriphFlags flag){
    *DEF_REGPROXY_APB1_EN &= uint32_t(~flag.bits);
}


void rcc_disable_periph(RccApb2PeriphFlags flag){
    *DEF_REGPROXY_APB2_EN &= uint32_t(~flag.bits);
}

void rcc_reset_periph(RccApb1PeriphFlags flag){
    *DEF_REGPROXY_APB1_RST &= uint32_t(~flag.bits);
}


void rcc_reset_periph(RccApb2PeriphFlags flag){
    *DEF_REGPROXY_APB2_RST &= uint32_t(~flag.bits);
}



}