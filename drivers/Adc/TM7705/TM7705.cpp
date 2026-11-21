#include "TM7705.hpp"

using namespace ymd;
using namespace ymd::drivers;


using Error = TM7705::Error;

template<typename T = void>    
using IResult = Result<T, Error>;


IResult<> TM7705_Transport::write_byte(uint8_t dat1){	//将数据dat1写入TM7705
    sclk_pin_ .set_high();
    for(uint8_t i=0;i<8;i++){
        sclk_pin_.set_low();
        clock::delay(1us);
        if(dat1&0x80) din_pin_ .set_high();	   //先写高位
        else        din_pin_.set_low();
        clock::delay(1us);
        sclk_pin_ .set_high();
        clock::delay(1us);
        dat1 <<= 1;
    }
    sclk_pin_ .set_high();
    din_pin_ .set_high();

    return Ok();
}


IResult<> TM7705_Transport::read_byte(uint8_t & ret){   //从TM7705寄存器读数据
    uint8_t i,dat2=0;
    sclk_pin_ .set_high();
    for(i=0;i<8;i++)
    {
        sclk_pin_.set_low();
        clock::delay(1us);
        dat2=(dat2<<1) | dout_pin_.read().to_bool();	  // 高位先读
        clock::delay(1us);
        sclk_pin_ .set_high();
        clock::delay(1us);
    }
    sclk_pin_ .set_high();
    ret = dat2;

    return Ok();
}


IResult<> TM7705_Transport::init(){
    sclk_pin_.mode_outpp();
    din_pin_.mode_outpp();
    sclk_pin_.set_high();
    din_pin_.set_high();
    dout_pin_ .set_high();
    drdy_pin_ .set_high();
    
    for(uint8_t i=0;i<40;i++){
        sclk_pin_.set_low();
        clock::delay(1us);
        sclk_pin_ .set_high();
        clock::delay(1us);
    }

    return Ok();
}
