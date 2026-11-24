#include "gpio_lld.hpp"
#include "core/sdk.hpp"


namespace ymd::lld{
#define COPY_CONST(a,b) std::conditional_t<\
    std::is_const_v<std::decay_t<decltype(a)>>,\
    std::add_const_t<b *>,\
    std::remove_const_t<b *>>\

#define SPL_INST(x) (reinterpret_cast<COPY_CONST(x, GPIO_TypeDef)>(x))

void gpio_set_high(void * inst, uint32_t mask){
    SPL_INST(inst)->BSHR = mask;
}

void gpio_set_low(void * inst, uint32_t mask){
    SPL_INST(inst)->BCR = mask;
}

void gpio_write_one(void * inst, uint32_t mask, BoolLevel level){
    //BSHR的寄存器在BCR前 {1->BSHR; 0->BCR} 使用逻辑操作而非判断以提高速度
    static_assert(__builtin_offsetof(GPIO_TypeDef, BSHR) + 4 == __builtin_offsetof(GPIO_TypeDef, BCR));
    *(&SPL_INST(inst)->BCR - int(level.to_bool())) = mask;
}


static size_t calc_pin_index_right_shifts(void * inst){
    #if defined(CH32V20X) || defined(CH32V30X) || defined(CH32L103)
    if(inst != GPIOC) return 0;
    if((* reinterpret_cast<volatile uint32_t *> (0x40022030) & 0x0F000000) != 0) return 0;
    return 13;
    #elif defined(USE_STM32_HAL_LIB)
    return 0;
    #endif
}


uint32_t gpio_fix_mask(void * inst, uint32_t mask){
    return mask >> calc_pin_index_right_shifts(inst);
}

size_t gpio_fix_index(void * inst, size_t index){
    return index - calc_pin_index_right_shifts(inst);
}

uint32_t gpio_read_all(void * inst){
    return static_cast<uint32_t>(SPL_INST(inst)->INDR);
}

void gpio_set_mode(void * p_inst, const size_t pin_index, const hal::GpioMode mode){
    volatile uint32_t & pin_cfgr = (pin_index >= 8 ? ((SPL_INST(p_inst) -> CFGHR)) : ((SPL_INST(p_inst) -> CFGLR)));
    volatile uint32_t & pin_outdr = SPL_INST(p_inst) -> OUTDR;
    const uint32_t pin_mask = uint32_t(1u << pin_index);

    {
        uint32_t tempreg = static_cast<uint32_t>(pin_cfgr);
        
        const auto shifts = ((pin_index % 8) * 4);
        tempreg &= (~(0xf << shifts));
        tempreg |= (mode.to_u8() << shifts);
        pin_cfgr = tempreg;
    }

    {
        uint32_t tempreg = pin_outdr;
        if(mode == hal::GpioMode::InPullUP){
            tempreg |= uint32_t(pin_mask);
        }else if(mode == hal::GpioMode::InPullDN){
            tempreg &= ~uint32_t(pin_mask);
        }
        pin_outdr = tempreg;
    }
}


hal::PortSource inst_to_portsource(const void * inst){
    const auto base = reinterpret_cast<uint32_t>(inst);
    switch(base){
        #ifdef GPIOA
        case GPIOA_BASE:
            return 'A';
        #endif
        #ifdef GPIOB
        case GPIOB_BASE:
            return 'B';
        #endif
        #ifdef GPIOC
        case GPIOC_BASE:
            return 'C';
        #endif
        #ifdef GPIOD
        case GPIOD_BASE:
            return 'D';
        #endif
        #ifdef GPIOE
        case GPIOE_BASE:
            return 'E';
        #endif
        #ifdef GPIOF
        case GPIOF_BASE:
            return 'F';
        #endif
        default:break;
    }
    __builtin_trap();
}

void * portsource_to_inst(hal::PortSource port) {
    switch (port) {
        #ifdef GPIOA
        case 'A': return reinterpret_cast<void *>(GPIOA_BASE);
        #endif
        #ifdef GPIOB
        case 'B': return reinterpret_cast<void *>(GPIOB_BASE);
        #endif
        #ifdef GPIOC
        case 'C': return reinterpret_cast<void *>(GPIOC_BASE);
        #endif
        #ifdef GPIOD
        case 'D': return reinterpret_cast<void *>(GPIOD_BASE);
        #endif
        #ifdef GPIOE
        case 'E': return reinterpret_cast<void *>(GPIOE_BASE);
        #endif
        #ifdef GPIOF
        case 'F': return reinterpret_cast<void *>(GPIOF_BASE);
        #endif
        default: break;
    }
    __builtin_trap();
}



void gpio_enable_rcc(void * inst, const Enable en){
    switch(reinterpret_cast<size_t>(inst)){
        #ifdef GPIOA_PRESENT
        case GPIOA_BASE:
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, (en == EN));
            break;
        #endif
        #ifdef GPIOB_PRESENT
        case GPIOB_BASE:
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, (en == EN));
            break;
        #endif
        #ifdef GPIOC_PRESENT
        case GPIOC_BASE:
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, (en == EN));
            break;
        #endif
        #ifdef GPIOD_PRESENT
        case GPIOD_BASE:
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, (en == EN));
            break;
        #endif
        #ifdef GPIOE_PRESENT
        case GPIOE_BASE:
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, (en == EN));
            break;
        #endif
    }

    __builtin_trap();
}


}