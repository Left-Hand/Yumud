
#include "core/utils/strong_flag.hpp"


namespace ymd::lld{



struct [[nodiscard]] RccAhbPeriphFlags:public StrongFlag32Base<RccAhbPeriphFlags>{
    using Self = RccAhbPeriphFlags;
    using Super = StrongFlag32Base<RccAhbPeriphFlags>;
};


#if defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
    || defined(CH32V30x_D8) || defined(CH32V30x_D8C)
/* AHB_peripheral */
[[maybe_unused]] static constexpr auto RCC_PERIPH_DMA1             = RccAhbPeriphFlags::from_bits(0x00000001);
[[maybe_unused]] static constexpr auto RCC_PERIPH_DMA2             = RccAhbPeriphFlags::from_bits(0x00000002);
[[maybe_unused]] static constexpr auto RCC_PERIPH_SRAM             = RccAhbPeriphFlags::from_bits(0x00000004);
[[maybe_unused]] static constexpr auto RCC_PERIPH_CRC              = RccAhbPeriphFlags::from_bits(0x00000040);
[[maybe_unused]] static constexpr auto RCC_PERIPH_FSMC             = RccAhbPeriphFlags::from_bits(0x00000100);
[[maybe_unused]] static constexpr auto RCC_PERIPH_RNG              = RccAhbPeriphFlags::from_bits(0x00000200);
[[maybe_unused]] static constexpr auto RCC_PERIPH_SDIO             = RccAhbPeriphFlags::from_bits(0x00000400);
[[maybe_unused]] static constexpr auto RCC_PERIPH_USBHS            = RccAhbPeriphFlags::from_bits(0x00000800);
[[maybe_unused]] static constexpr auto RCC_PERIPH_OTG_FS           = RccAhbPeriphFlags::from_bits(0x00001000);

#if defined(CH32V30x)
[[maybe_unused]] static constexpr auto RCC_PERIPH_DVP                = RccAhbPeriphFlags::from_bits(0x00002000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_ETH_MAC            = RccAhbPeriphFlags::from_bits(0x00004000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_ETH_MAC_Tx         = RccAhbPeriphFlags::from_bits(0x00008000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_ETH_MAC_Rx         = RccAhbPeriphFlags::from_bits(0x00010000);
#endif

#ifdef CH32V20x_D8W
[[maybe_unused]] static constexpr auto RCC_PERIPH_BLE_CRC          = RccAhbPeriphFlags::from_bits(0x00030040);
#endif

#endif

#if defined(CH32L103)
[[maybe_unused]] static constexpr auto RCC_PERIPH_DMA1             = RccAhbPeriphFlags::from_bits(0x00000001u);
[[maybe_unused]] static constexpr auto RCC_PERIPH_SRAM             = RccAhbPeriphFlags::from_bits(0x00000004u);
[[maybe_unused]] static constexpr auto RCC_PERIPH_CRC              = RccAhbPeriphFlags::from_bits(0x00000040u);
[[maybe_unused]] static constexpr auto RCC_PERIPH_USBFS            = RccAhbPeriphFlags::from_bits(0x00001000u);
[[maybe_unused]] static constexpr auto RCC_PERIPH_USBPD            = RccAhbPeriphFlags::from_bits(0x00020000u);
#endif


struct [[nodiscard]] RccApb1PeriphFlags:public StrongFlag32Base<RccApb1PeriphFlags>{
    using Super = StrongFlag32Base<RccApb1PeriphFlags>;
};





#if defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
    || defined(CH32V30x_D8) || defined(CH32V30x_D8C)
/* APB1_peripheral */
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM2            = RccApb1PeriphFlags::from_bits(0x00000001);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM3            = RccApb1PeriphFlags::from_bits(0x00000002);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM4            = RccApb1PeriphFlags::from_bits(0x00000004);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM5            = RccApb1PeriphFlags::from_bits(0x00000008);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM6            = RccApb1PeriphFlags::from_bits(0x00000010);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM7            = RccApb1PeriphFlags::from_bits(0x00000020);
[[maybe_unused]] static constexpr auto RCC_PERIPH_UART6           = RccApb1PeriphFlags::from_bits(0x00000040);
[[maybe_unused]] static constexpr auto RCC_PERIPH_UART7           = RccApb1PeriphFlags::from_bits(0x00000080);
[[maybe_unused]] static constexpr auto RCC_PERIPH_UART8           = RccApb1PeriphFlags::from_bits(0x00000100);
[[maybe_unused]] static constexpr auto RCC_PERIPH_WWDG            = RccApb1PeriphFlags::from_bits(0x00000800);
[[maybe_unused]] static constexpr auto RCC_PERIPH_SPI2            = RccApb1PeriphFlags::from_bits(0x00004000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_SPI3            = RccApb1PeriphFlags::from_bits(0x00008000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_USART2          = RccApb1PeriphFlags::from_bits(0x00020000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_USART3          = RccApb1PeriphFlags::from_bits(0x00040000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_UART4           = RccApb1PeriphFlags::from_bits(0x00080000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_UART5           = RccApb1PeriphFlags::from_bits(0x00100000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_I2C1            = RccApb1PeriphFlags::from_bits(0x00200000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_I2C2            = RccApb1PeriphFlags::from_bits(0x00400000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_USB             = RccApb1PeriphFlags::from_bits(0x00800000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_CAN1            = RccApb1PeriphFlags::from_bits(0x02000000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_CAN2            = RccApb1PeriphFlags::from_bits(0x04000000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_BKP             = RccApb1PeriphFlags::from_bits(0x08000000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_PWR             = RccApb1PeriphFlags::from_bits(0x10000000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_DAC             = RccApb1PeriphFlags::from_bits(0x20000000);
#endif


#if defined(CH32L103)
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM2            = RccApb1PeriphFlags::from_bits(0x00000001);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM3            = RccApb1PeriphFlags::from_bits(0x00000002);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM4            = RccApb1PeriphFlags::from_bits(0x00000004);
[[maybe_unused]] static constexpr auto RCC_PERIPH_WWDG            = RccApb1PeriphFlags::from_bits(0x00000800);
[[maybe_unused]] static constexpr auto RCC_PERIPH_SPI2            = RccApb1PeriphFlags::from_bits(0x00004000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_USART2          = RccApb1PeriphFlags::from_bits(0x00020000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_USART3          = RccApb1PeriphFlags::from_bits(0x00040000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_USART4          = RccApb1PeriphFlags::from_bits(0x00080000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_I2C1            = RccApb1PeriphFlags::from_bits(0x00200000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_I2C2            = RccApb1PeriphFlags::from_bits(0x00400000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_CAN1            = RccApb1PeriphFlags::from_bits(0x02000000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_BKP             = RccApb1PeriphFlags::from_bits(0x08000000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_PWR             = RccApb1PeriphFlags::from_bits(0x10000000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_LPTIM           = RccApb1PeriphFlags::from_bits(0x80000000);
#endif



struct [[nodiscard]] RccApb2PeriphFlags:public StrongFlag32Base<RccApb2PeriphFlags>{
    using Super = StrongFlag32Base<RccApb2PeriphFlags>;
};

#if defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) \
    || defined(CH32V30x_D8) || defined(CH32V30x_D8C)
/* APB2_peripheral */
[[maybe_unused]] static constexpr auto RCC_PERIPH_AFIO            = RccApb2PeriphFlags::from_bits(0x00000001);
[[maybe_unused]] static constexpr auto RCC_PERIPH_GPIOA           = RccApb2PeriphFlags::from_bits(0x00000004);
[[maybe_unused]] static constexpr auto RCC_PERIPH_GPIOB           = RccApb2PeriphFlags::from_bits(0x00000008);
[[maybe_unused]] static constexpr auto RCC_PERIPH_GPIOC           = RccApb2PeriphFlags::from_bits(0x00000010);
[[maybe_unused]] static constexpr auto RCC_PERIPH_GPIOD           = RccApb2PeriphFlags::from_bits(0x00000020);
[[maybe_unused]] static constexpr auto RCC_PERIPH_GPIOE           = RccApb2PeriphFlags::from_bits(0x00000040);
[[maybe_unused]] static constexpr auto RCC_PERIPH_ADC1            = RccApb2PeriphFlags::from_bits(0x00000200);
[[maybe_unused]] static constexpr auto RCC_PERIPH_ADC2            = RccApb2PeriphFlags::from_bits(0x00000400);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM1            = RccApb2PeriphFlags::from_bits(0x00000800);
[[maybe_unused]] static constexpr auto RCC_PERIPH_SPI1            = RccApb2PeriphFlags::from_bits(0x00001000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM8            = RccApb2PeriphFlags::from_bits(0x00002000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_USART1          = RccApb2PeriphFlags::from_bits(0x00004000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM9            = RccApb2PeriphFlags::from_bits(0x00080000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM10           = RccApb2PeriphFlags::from_bits(0x00100000);

#endif

#if defined(CH32L103)
/* PB2_peripheral */
[[maybe_unused]] static constexpr auto RCC_PERIPH_AFIO            = RccApb2PeriphFlags::from_bits(0x00000001);
[[maybe_unused]] static constexpr auto RCC_PERIPH_GPIOA           = RccApb2PeriphFlags::from_bits(0x00000004);
[[maybe_unused]] static constexpr auto RCC_PERIPH_GPIOB           = RccApb2PeriphFlags::from_bits(0x00000008);
[[maybe_unused]] static constexpr auto RCC_PERIPH_GPIOC           = RccApb2PeriphFlags::from_bits(0x00000010);
[[maybe_unused]] static constexpr auto RCC_PERIPH_GPIOD           = RccApb2PeriphFlags::from_bits(0x00000020);
[[maybe_unused]] static constexpr auto RCC_PERIPH_ADC1            = RccApb2PeriphFlags::from_bits(0x00000200);
[[maybe_unused]] static constexpr auto RCC_PERIPH_TIM1            = RccApb2PeriphFlags::from_bits(0x00000800);
[[maybe_unused]] static constexpr auto RCC_PERIPH_SPI1            = RccApb2PeriphFlags::from_bits(0x00001000);
[[maybe_unused]] static constexpr auto RCC_PERIPH_USART1          = RccApb2PeriphFlags::from_bits(0x00004000);
#endif

struct [[nodiscard]] RccAllPeriphFlags final{

    RccAhbPeriphFlags ahb;
    RccApb1PeriphFlags apb1;
    RccApb2PeriphFlags apb2;

    constexpr RccAllPeriphFlags & operator |(RccAhbPeriphFlags _ahb){
        this->ahb = this->ahb | _ahb;
        return *this;
    }

    constexpr RccAllPeriphFlags & operator |(RccApb1PeriphFlags _apb1){
        this->apb1 = this->apb1 | _apb1;
        return *this;
    }

    constexpr RccAllPeriphFlags & operator |(RccApb2PeriphFlags _apb2){
        this->apb2 = this-> apb2 | _apb2;
        return *this;
    }
};


void rcc_enable_periph(RccAhbPeriphFlags flag);
void rcc_enable_periph(RccApb1PeriphFlags flag);
void rcc_enable_periph(RccApb2PeriphFlags flag);

void rcc_disable_periph(RccAhbPeriphFlags flag);
void rcc_disable_periph(RccApb1PeriphFlags flag);
void rcc_disable_periph(RccApb2PeriphFlags flag);

void rcc_reset_periph(RccApb1PeriphFlags flag);
void rcc_reset_periph(RccApb2PeriphFlags flag);

inline void rcc_enable_periph(RccAllPeriphFlags flag){
    rcc_enable_periph(flag.ahb);
    rcc_enable_periph(flag.apb1);
    rcc_enable_periph(flag.apb2);
}

inline void rcc_disable_periph(RccAllPeriphFlags flag){
    rcc_enable_periph(flag.ahb);
    rcc_enable_periph(flag.apb1);
    rcc_enable_periph(flag.apb2);
}


enum class [[nodiscard]] AdcClockSource:uint8_t{

};

}