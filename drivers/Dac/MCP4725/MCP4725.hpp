#pragma once

// https://blog.csdn.net/qq_43547520/article/details/131880984


#include "mcp4725_prelude.hpp"
namespace ymd::drivers{

class MCP4725 final:public MCP4725_Prelude{
public:

    hal::I2cDrv i2c_drv;

    struct VoltageCode{
        uint16_t bits;

        static constexpr VoltageCode from_mv(const uint16_t mv){
            const uint16_t Dn = ( 4096 * mv) / VREF_5V; //这里的VREF_5V定义为5000
            return {Dn};
        }
    };

    //使用快速模式写命令写DAC寄存器
    [[nodsicard]] IResult<> write_volt(const VoltageCode vc){
        return write_u16(vc.bits);
    }
    
    [[nodsicard]] IResult<> write_u16(uint16_t data){
        if(const auto res = i2c_drv.write_reg(uint8_t(data >> 8), uint8_t(data));
            res.is_err()) return Err(res.unwrap_err());
        return Ok();
    }

};

}