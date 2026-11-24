#pragma once

//这个驱动已经完成
//这个驱动已经通过测试

#include "ads7830_prelude.hpp"

namespace ymd::drivers{

struct ADS7830 final:
    public ADS7830_Prelude{
public:
    using Transport = ADS7830_Transport;

    explicit ADS7830(
        Some<hal::I2cBase *> i2c, 
        const hal::I2cSlaveAddr<7> i2c_addr = DEFAULT_I2C_ADDR
    ):
        transport_(hal::I2cDrv(i2c, i2c_addr)){;}

    IResult<> init();

    IResult<> validate();

    IResult<ConvResult> read_pos_channel(const ChannelSelection nth);
    IResult<ConvResult> read_channel(const PairSelection ch);

    void set_pwdn_sel(const PowerDownSel sel){
        pwdn_sel_ = sel;
    }
private:
    Transport transport_;
    PowerDownSel pwdn_sel_ = PowerDownSel::RefOn_AdcOn;
};

}