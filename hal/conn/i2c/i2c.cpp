#include "i2c.hpp"
#include "hal/gpio/pin.hpp"

#include "ral/i2c.hpp"
#include "core/sdk.hpp"


using namespace ymd::hal;
using namespace ymd;

#define COPY_CONST(a,b) std::conditional_t<\
    std::is_const_v<std::decay_t<decltype(a)>>,\
    std::add_const_t<b *>,\
    std::remove_const_t<b *>>\

#define SPL_INST(x) (reinterpret_cast<COPY_CONST(x, I2C_TypeDef)>(x))
#define RAL_INST(x) (reinterpret_cast<COPY_CONST(x, ral::I2C_Def)>(x))



static hal::PinErased  i2c_get_scl(const void * inst, const uint8_t remap){
    (void)remap;
    switch(reinterpret_cast<uint32_t>(inst)){
        #ifdef I2C1_PRESENT
        case I2C1_BASE:
            return I2C1_SCL_PIN.into();
        #endif

        #ifdef I2C2_PRESENT
        case I2C2_BASE:
            return I2C2_SCL_PIN.into();
        #endif
    }

    __builtin_unreachable();
}

static hal::PinErased  i2c_get_sda(const void * inst, const uint8_t remap){
    (void)remap;
    switch(reinterpret_cast<uint32_t>(inst)){
        #ifdef I2C1_PRESENT
        case I2C1_BASE:
            return I2C1_SDA_PIN.into();
        #endif

        #ifdef I2C2_PRESENT
        case I2C2_BASE:
            return I2C2_SDA_PIN.into();
        #endif
    }
    __builtin_unreachable();
}


I2c::I2c(void * inst):
    p_inst_(inst),
    scl_(i2c_get_scl(inst, 0)), 
    sda_(i2c_get_sda(inst, 0))
    {;}

static constexpr Nth i2c_calc_nth([[maybe_unused]] const uintptr_t p_inst_base){
    switch(p_inst_base){
        #ifdef I2C1_PRESENT
        case I2C1_BASE:
            return 1_nth;
            break;
        #endif

        #ifdef I2C2_PRESENT
        case I2C2_BASE:
            return 2_nth;
            break;
        #endif
    }
    __builtin_trap();
}

static void i2c_enable_rcc(
    [[maybe_unused]] const Nth i2c_nth, 
    [[maybe_unused]] const Enable en
){
    switch(i2c_nth.count()){
        #ifdef I2C1_PRESENT
        case 1:
            RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, en == EN);
            if(I2C1_REMAP){
                GPIO_PinRemapConfig(GPIO_Remap_I2C1, en == EN);
            }
            break;
        #endif

        #ifdef I2C2_PRESENT
        case 2:
            RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C2, en == EN);
            break;
        #endif

        default:
            break;
    }
}
void I2c::enable_rcc(const Enable en){
    i2c_enable_rcc(i2c_calc_nth(reinterpret_cast<uintptr_t>(p_inst_)), en);
}



bool I2c::locked(){
    return bool(SPL_INST(p_inst_)->STAR2 & I2C_STAR2_BUSY) 
        & bool(!(SPL_INST(p_inst_)->STAR1 & I2C_STAR1_STOPF));
}

void I2c::init(const uint32_t baudrate){
    enable_rcc(EN);

    scl().mode_afod();
    sda().mode_afod();

    I2C_InitTypeDef I2C_InitStructure;
    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_OwnAddress1 = 0x80;
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_InitStructure.I2C_ClockSpeed = baudrate;
    I2C_Init(SPL_INST(p_inst_), &I2C_InitStructure);
    I2C_Cmd(SPL_INST(p_inst_), ENABLE);

    enable_hw_timeout(EN);
}

void I2c::reset(){
    I2C_Cmd(SPL_INST(p_inst_),DISABLE);
    __nopn(4);
    I2C_Cmd(SPL_INST(p_inst_),ENABLE);
    __nopn(2);
    SPL_INST(p_inst_)->CTLR1 |= I2C_CTLR1_SWRST;
    __nopn(4);
    SPL_INST(p_inst_)->CTLR1 &= ~I2C_CTLR1_SWRST;
}

void I2c::enable_hw_timeout(const Enable en){
    if(en == EN) SPL_INST(p_inst_)->STAR1 |= I2C_STAR1_TIMEOUT;
    else SPL_INST(p_inst_)->STAR1 &= ~I2C_STAR1_TIMEOUT;
}

hal::HalResult I2c::unlock_bus(){
    if(locked()){
        I2C_Cmd(SPL_INST(p_inst_), DISABLE);

        scl().mode_outpp();
        sda().mode_outpp();

        volatile uint32_t _;

        for(uint8_t i = 0; i < 9; i++){

            scl().set_high();
            _ = 32;
            while(_ --);

            scl().set_low();

            _ = 32;
            while(_ --);
        }

        scl().mode_afod();
        sda().mode_afod();

        I2C_Cmd(SPL_INST(p_inst_), ENABLE);
        reset();

        return hal::HalResult::Ok();
    }

    return hal::HalResult::Ok();
}

void I2c::trail(){
    I2C_GenerateSTOP(SPL_INST(p_inst_), ENABLE);
    // I2C_AcknowledgeConfig(SPL_INST(p_inst_), ENABLE);
}


hal::HalResult I2c::lead(const hal::I2cSlaveAddrWithRw req){
    const auto address = req.addr_without_rw();
    const bool is_read = req.is_read();

    I2C_GenerateSTART(SPL_INST(p_inst_), ENABLE);

    while(I2C_CheckEvent(SPL_INST(p_inst_), I2C_EVENT_MASTER_MODE_SELECT) 
        == ErrorStatus::NoREADY);

    I2C_Send7bitAddress(SPL_INST(p_inst_), address & 0xFE, 
        is_read ? I2C_Direction_Receiver : I2C_Direction_Transmitter);

    while(I2C_CheckEvent(SPL_INST(p_inst_), is_read ? 
        I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED :  I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED) 
        == ErrorStatus::NoREADY);

    return hal::HalResult::Ok();
}

hal::HalResult I2c::write(const uint32_t data){
    I2C_SendData(SPL_INST(p_inst_), data);
    while(I2C_CheckEvent(SPL_INST(p_inst_), I2C_EVENT_MASTER_BYTE_TRANSMITTED) 
        == ErrorStatus::NoREADY);
    return hal::HalResult::Ok();
}

hal::HalResult I2c::read(uint8_t & data, const Ack ack){
    I2C_AcknowledgeConfig(SPL_INST(p_inst_), ack == ACK);
    while(I2C_GetFlagStatus(SPL_INST(p_inst_), I2C_FLAG_RXNE) == ErrorStatus::NoREADY);

    data = I2C_ReceiveData(SPL_INST(p_inst_));
    return hal::HalResult::Ok();
}

