#include "LT8960L_Errno.hpp"

using namespace ymd;
using namespace ymd::drivers;

template<typename T = void>
using IResult = Result<T, Error>;

IResult<> LT8960L::set_pa_current(const uint8_t current){
    auto reg = RegCopy(regs_.pa_config_reg);
    reg.pa_current = current;
    return write_reg(reg);
}

IResult<> LT8960L::set_pa_gain(const uint8_t gain){
    auto reg = RegCopy(regs_.pa_config_reg);
    reg.pa_gain = gain;
    return write_reg(reg);
}
IResult<> LT8960L::set_brclk_sel(const BrclkSel brclk_sel){
    auto reg = RegCopy(regs_.config1_reg);
    reg.brclk_sel = uint16_t(brclk_sel);
    return write_reg(reg);
}

IResult<> LT8960L::clear_fifo_write_ptr(){
    auto reg = RegCopy(regs_.fifo_ptr_reg);
    reg.clear_write_ptr = 1;
    return write_reg(reg);
}

IResult<> LT8960L::clear_fifo_read_ptr(){
    auto reg = RegCopy(regs_.fifo_ptr_reg);
    reg.clear_read_ptr = 1;
    return write_reg(reg);

}

IResult<> LT8960L::set_syncword(const uint32_t syncword){
    {
        auto reg = RegCopy(regs_.sync_word0_reg);
        reg.word[0] = uint8_t(syncword & 0xff);
        reg.word[1] = uint8_t(syncword >> 8);

        if(const auto res = write_reg(reg);
            res.is_err()) return Err(res.unwrap_err());
    }

    {
        auto reg = RegCopy(regs_.sync_word1_reg);
        reg.word[0] = uint8_t(syncword >> 16);
        reg.word[1] = uint8_t(syncword >> 24);

        if(const auto res = write_reg(reg);
            res.is_err()) return Err(res.unwrap_err());
    }

    return Ok();
}

IResult<> LT8960L::set_retrans_time(const uint8_t times){
    auto reg = RegCopy(regs_.config2_reg);
    reg.retrans_times = times - 1;
    
    return write_reg(reg);
}

IResult<> LT8960L::enable_autoack(const Enable en){
    auto reg = RegCopy(regs_.config3_reg);
    reg.autoack_en = (en == EN);
    return write_reg(reg);
}


IResult<> LT8960L::wake(){
    // 第二步：写0x38寄存器0xBFFE//唤醒射频防止射频正处在SLEEP状态。
    // 第三步：写0x38寄存器0xBFFD//执行复位操作
    regs_.i2c_oper_reg.as_bits_mut() = 0xBFFE;
    if(const auto res = write_reg(0x38, 0xBFFE);
        res.is_err()) return Err(res.unwrap_err());
    if(const auto res = write_reg(0x38, 0xBFFD);
        res.is_err()) return Err(res.unwrap_err());
    return Ok();
}

IResult<> LT8960L::set_tx_power(const LT8960L::Power power){
    const uint16_t code = [](const LT8960L::Power power_){
        switch(power_){
            case Power::_8_Db :return 0x7830;
            case Power::_6_Db :return 0x7930;
            case Power::_5_Db :return 0x7a30;
            case Power::_3_4_Db :return 0x7b30;
            case Power::_0_2_Db :return 0x7c30;
            case Power::_n1_5_Db :return 0x7d30;
            case Power::_n4_Db :return 0x7e30;
            case Power::_n7_Db :return 0x7f30;
            case Power::_n9_Db :return 0x3f30;
            case Power::_n13_Db :return 0x3fb0;
            case Power::_n19_Db :return 0x3fc0;
            default: __builtin_unreachable();
        }
    }(power);

    auto reg = RegCopy(regs_.pa_config_reg);
    reg.as_bits_mut() = code;
    return write_reg(reg);
}

IResult<> trasmit_rf(const std::span<uint8_t> buf){
    (void)buf;
    TODO();
    return Ok();
}

IResult<> LT8960L::set_datarate(LT8960L::DataRate rate){
    // 参考来源

    // 无许可证声明
    // https://github.com/IOsetting/py32f0-template/blob/main/Examples/PY32F002B/LL/GPIO/LT8960L_Wireless/LT8960Ldrv.c
    


    auto change_datarate = [this](DataRate rate_){
        this->datarate_ = rate_;
        return IResult<>(Ok());
    };

    switch(rate){
        case DataRate::_1M:
            if(const auto res = write_reg(15, 0x65CC);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg(17, 0x6000);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg( 8, 0x6c90);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg(44, 0x0100);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg(45, 0x0080);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = change_datarate(rate);   
                res.is_err()) return Err(res.unwrap_err());
            return Ok();
                
        case DataRate::_250K:
            if(const auto res = write_reg( 8, 0x6c90);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg(44, 0x0400);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg(45, 0x0552);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = change_datarate(rate);
                res.is_err()) return Err(res.unwrap_err());    
            return Ok();

        case DataRate::_125K:
            if(const auto res = write_reg(15, 0x644C);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg(17, 0x0000);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg( 8, 0x6c90);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg(44, 0x0800);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg(45, 0x0552);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = change_datarate(rate);
                res.is_err()) return Err(res.unwrap_err()); 
            return Ok();
                
                
        case DataRate::_62_5K :
            if(const auto res = write_reg( 8, 0x6c50);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg(44, 0x1000);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = write_reg(45, 0x0552);
                res.is_err()) return Err(res.unwrap_err());
            if(const auto res = change_datarate(rate); 
                res.is_err()) return Err(res.unwrap_err());
            return Ok();
        }
    __builtin_unreachable();

}


IResult<> LT8960L::sleep(){
    if(const auto res = write_reg(7,0);
        res.is_err()) return Err(res.unwrap_err());
    if(const auto res = write_reg(35,0x4300);
        res.is_err()) return Err(res.unwrap_err());
    return Ok();
}

IResult<> LT8960L::enable_analog(const Enable en){
    if(en == EN){
        if(const auto res = write_reg(15, 0xEC4C);
            res.is_err()) return Err(res.unwrap_err());
        if(const auto res = write_reg(17, 0x0000);
            res.is_err()) return Err(res.unwrap_err());
        return Ok();
    }else{
        if(const auto res = write_reg(15, 0xEDCC);
            res.is_err()) return Err(res.unwrap_err());
        if(const auto res = write_reg(17, 0x634F);
            res.is_err()) return Err(res.unwrap_err());
        return Ok();
    }
}


IResult<> LT8960L::change_carrier(const Channel ch){
    if(const auto res = write_reg(7,0);
        res.is_err()) return Err(res.unwrap_err());
    if(const auto res = write_reg(28,0x1802);
        res.is_err()) return Err(res.unwrap_err());
    if(const auto res = write_reg(44,0x0100)            ;
        res.is_err()) return Err(res.unwrap_err());
    if(const auto res = write_reg(45,0x0080)            ;
        res.is_err()) return Err(res.unwrap_err());
    if(const auto res = write_reg(41,0x0000);
        res.is_err()) return Err(res.unwrap_err());
    if(const auto res = write_reg(52, 0x8080);
        res.is_err()) return Err(res.unwrap_err());
    // if(const auto res = fill_fifo(0, 16);
    //     res.is_err()) return Err(res.unwrap_err());
    if(const auto res = write_reg(8,0x6C90);
        res.is_err()) return Err(res.unwrap_err());
    if(const auto res = set_rf_channel_and_enter_tx(ch)  ;
        res.is_err()) return Err(res.unwrap_err());
    return Ok();
}

IResult<> LT8960L::clear_fifo_write_and_read_ptr(){
auto reg = RegCopy(regs_.fifo_ptr_reg);
    reg.clear_read_ptr = 1;
    reg.clear_write_ptr = 1;
    return write_reg(reg);
}


IResult<> LT8960L::start_listen_pkt(){
    if(use_hw_pkt_){
        return transport_.start_hw_listen_pkt();
    }
    return Ok();
}

IResult<bool> LT8960L::is_pkt_ready(){
    if(use_hw_pkt_){
        return transport_.check_and_skip_hw_listen_pkt();
    }
    auto & reg = regs_.rf_synthlock_reg;
    if(const auto res = read_reg(reg); 
        res.is_err()) return Err(res.unwrap_err());
    return Ok(bool(reg.pkt_flag_txrx));
}

IResult<bool> LT8960L::is_rst_done(){
    auto & reg = regs_.rf_synthlock_reg;
    if(const auto res = read_reg(reg); 
        res.is_err()) return Err(res.unwrap_err());
    return Ok(bool(reg.i2c_soft_rstn));
}

// IResult<> LT8960L::wait_pkt_ready(const uint timeout){
//     return 
//     wait(timeout, 
//         [this]{return is_pkt_ready()
//         .and_then([](bool rdy) -> IResult<>{
//             if(not) 
//                 rdy return Err(Error(Error::TransmitTimeout));
//             if (rdy) return Ok();
//         });}
//     );
// }

// IResult<> LT8960L::wait_rst_done(const uint timeout){
//     return Ok();
// }

IResult<> LT8960L::enable_gain_weaken(const Enable en){
    // 1Mbps数据率传输近距离存在阻塞死区（收发相距15cm内增益过强导致
    // 通讯变差），推荐用户使用62.5Kbps传输距离更远且不存在死区。也可
    // 通过降低接收灵敏度减少死区范围，具体操作: 0x38寄存器写0xBCDF
    // 0x0F 寄存器写0x643C 降低接收灵敏度缩小死区。如需恢复灵敏度，用户
    // 可0x38寄存器写0XBFFF，0x0F寄存器写0x644C恢复灵敏度。
    if(en == EN){
        if(const auto res = write_reg(0x38, 0xbcdf);
            res.is_err()) return Err(res.unwrap_err());
        if(const auto res = write_reg(0x0f, 0x643c);
            res.is_err()) return Err(res.unwrap_err());
        return Ok();
    }else{
        if(const auto res = write_reg(0x38, 0xBFFF);
            res.is_err()) return Err(res.unwrap_err());
        if(const auto res = write_reg(0x0f, 0x644C);
            res.is_err()) return Err(res.unwrap_err());
        return Ok();
    }
}

IResult<> LT8960L::ensure_correct_0x08(){
auto reg = RegCopy(regs_.reg8);
    if((!on_ble_) and datarate_ == DataRate::_62_5K){
        if(reg.to_bits() != 0x6c50) reg.as_bits_mut() = 0x6c50;
        return write_reg(reg);
    }else{
        if(reg.to_bits() != 0x6c90) reg.as_bits_mut() = 0x6c90;
        return write_reg(reg);
    }
}


IResult<> LT8960L_Transport::write_reg(
    uint8_t reg_addr, 
    uint16_t reg_val
){
    return retry(2, [&]{return this->_write_reg(reg_addr, reg_val);});
}

IResult<> LT8960L_Transport::read_reg(
    uint8_t reg_addr, 
    uint16_t & reg_val
){
    return retry(2, [&]{return this->_read_reg(reg_addr, reg_val);});
}



IResult<> LT8960L::set_preamble_bytes(const uint bytes){
    LT8960L_ASSERT(bytes <= 0x0f, "preamble bytes must be less than 0x0f");

    auto reg = RegCopy(regs_.config1_reg);
    reg.preamble_len = bytes - 1;
    return write_reg(reg);
}

IResult<> LT8960L::set_syncword_bytes(const uint bytes){
    LT8960L_ASSERT(bytes <= 0x0f, "preamble bytes must be less than 0x0f");
    
    auto reg = RegCopy(regs_.config1_reg);
    reg.syncword_len = (bytes / 2) - 1;
    return write_reg(reg);
}

IResult<> LT8960L::set_trailer_bits(const uint bits){
    LT8960L_ASSERT(bits <= 0X0f, "preamble bytes must be less than 0x0f");
    
    auto reg = RegCopy(regs_.config1_reg);
    reg.trailer_len = (bits - 4) >> 1;
    return write_reg(reg);
}

IResult<> LT8960L_Transport::_write_reg(
    uint8_t reg_addr, 
    uint16_t reg_val
){
    auto guard = i2c_.create_guard();
    
    if(const auto res = i2c_.borrow(hal::I2cSlaveAddrWithRw::from_8bits(reg_addr));
        res.is_err()) return Err(res.unwrap_err());

    if(const auto res = i2c_.write_byte(reg_val >> 8);
        res.is_err()) return Err(res.unwrap_err()); 

    if(const auto res = i2c_.write_byte(reg_val);  
        res.is_err()) return Err(res.unwrap_err()); 


    return Ok();
}

IResult<> LT8960L_Transport::_read_reg(
    uint8_t reg_addr, 
    uint16_t & reg_val
){
    auto guard = i2c_.create_guard();
    

    if(const auto res = i2c_.borrow(hal::I2cSlaveAddrWithRw::from_8bits(reg_addr | 0x80));
        res.is_err()) return Err(Error(res.unwrap_err()));

    {
        uint8_t dummy = 0; 
        if(const auto res = i2c_.read_byte(dummy, ACK); 
            res.is_err()) return Err(Error(res.unwrap_err()));
        reg_val = (dummy & 0xff)<< 8;
    }

    {
        uint8_t dummy = 0; 
        if(const auto res = i2c_.read_byte(dummy, NACK); 
            res.is_err()) return Err(Error(res.unwrap_err()));
        reg_val |= (dummy & 0xff);
    };

    return Ok();
}



IResult<size_t> LT8960L::read_fifo(std::span<uint8_t> buf){
    return transport_.read_bulk(Regs::R16_Fifo::REG_ADDR, buf)
        // .if_ok([&](){clear_fifo_write_and_read_ptr().unwrap();})
    ;
}

IResult<> LT8960L::set_pack_type(const PacketType ptype){
    auto reg = RegCopy(regs_.config1_reg);
    reg.packet_type = uint8_t(ptype);
    return write_reg(reg);
}

IResult<> LT8960L::set_fifo_full_threshold(const uint thd){
    auto reg = RegCopy(regs_.threshold_reg);
    reg.fifo_full_threshold = thd;
    return write_reg(reg);
}


IResult<> LT8960L::set_fifo_empty_threshold(const uint thd){
    auto reg = RegCopy(regs_.threshold_reg);
    reg.fifo_empty_threshold = thd;
    return write_reg(reg);
}


IResult<> LT8960L::set_syncword_tolerance_bits(const uint bits){
    // 认为SYNCWORD为正确的阈值
    // 07H表示可以错6bits，01H表示0bit可以错0bits
    auto reg = RegCopy(regs_.threshold_reg);
    // reg.syncword_threshold = (bits == 0 ? 0 : bits + 1);
    reg.syncword_threshold = (bits + 1);
    return write_reg(reg);
}


IResult<bool> LT8960L::is_rfsynth_locked(){
    auto & reg = regs_.rf_synthlock_reg;
    if(const auto res = read_reg(reg); 
        res.is_err()) return Err(res.unwrap_err()); 
    return Ok(bool(reg.synth_locked));
}


IResult<> LT8960L::set_rf_channel(const Channel ch, const bool tx, const bool rx){
auto reg = RegCopy(regs_.rf_config_reg);
    reg.tx_en = tx;
    reg.rx_en = rx;
    reg.rf_channel_no = ch.to_u8();
    return write_reg(reg);
}

IResult<> LT8960L::set_radio_mode(const bool is_rx){
    auto reg = RegCopy(regs_.rf_config_reg);
    if(is_rx){
        reg.tx_en = false;
        reg.rx_en = true;
    }else{
        reg.rx_en = false;
        reg.tx_en = true;
    }
    return write_reg(reg);
}


IResult<> LT8960L::reset(){
    // LT8960L Datasheet v1.1 Page16
    // 第一步：延时20ms//保证初次上电,电路稳定。

    while(clock::millis() < 20ms){clock::delay(4ms);}
    return retry(3, [this](){return this -> wakeup();});
    // return retry(3, [this]() -> IResult<>{return Err(Error::PacketOverlength);});
}

IResult<> LT8960L::validate(){
    uint16_t buf = 0;

    if(const auto res = reset() ;
        res.is_err()) return Err(res.unwrap_err());
    if(const auto res = read_reg(Regs::R16_ChipId::REG_ADDR, buf);
        res.is_err()) return Err(res.unwrap_err());
    if((buf == Regs::R16_ChipId::key))
        return Err(Error::ChipIdMismatch);
    return Ok();
}

IResult<bool> LT8960L_Transport::check_and_skip_hw_listen_pkt(){
    bool is_completed = i2c_.sda_pin().read() == HIGH;
    if(is_completed) i2c_.sda_pin().set_high();
    return Ok(is_completed);
}



IResult<bool> LT8960L::is_receiving(){
    auto & reg = regs_.flag_reg;
    if(const auto res = read_reg(reg); 
        res.is_err()) return Err(res.unwrap_err());

    return Ok(bool(reg.rev_sync));
}

IResult<> LT8960L_Transport::start_hw_listen_pkt(){
    i2c_.scl_pin().set_low(); 
    i2c_.sda_pin().set_high(); 
    i2c_.sda_pin().mode_inpu();

    return Ok();
}


IResult<> LT8960L_Transport::init(){
    i2c_.init({
        .baudrate = hal::NearestFreq(600'000)
    });
    return Ok();
}

IResult<size_t> LT8960L_Transport::read_bulk(uint8_t reg_addr, std::span<uint8_t> pbuf){


    auto guard = i2c_.create_guard();
    uint8_t len = 0;
    bool is_invalid = false;

    LT8960L_ASSERT(pbuf.size() <= 0xff, "app given buf length too long");

    if(const auto res = i2c_.borrow(hal::I2cSlaveAddrWithRw::from_8bits(static_cast<uint8_t>(reg_addr | 0x80)));
        res.is_err()) return Err(Error(res.unwrap_err()));

    if(const auto res = i2c_.read_byte(len, ACK);
        res.is_err()) return Err(Error(res.unwrap_err()));
    
    if(len > LT8960L_MAX_PACKET_SIZE or len > pbuf.size()) {
        // LT8960L_PANIC("read_byte buf length too long", len);
        // return hal::BusError::LengthOverflow;
        is_invalid = true;
    }


    for(uint8_t i = 0; i < len; i++){
        const auto res = i2c_.read_byte(pbuf[i], (i == len - 1 ? NACK : ACK));
        if(res.is_err()) return Err(res.unwrap_err());
    }

    return Ok(is_invalid ? 0 : len);
}


IResult<size_t> LT8960L_Transport::write_bulk(uint8_t reg_addr, std::span<const uint8_t> pbuf){
    
    auto guard = i2c_.create_guard();
    
    LT8960L_ASSERT(pbuf.size() <= 0xff, "buf length too long");

    if(const auto res = i2c_.borrow(hal::I2cSlaveAddrWithRw::from_8bits(reg_addr));
        res.is_err()) return Err(Error(res.unwrap_err()));


    if(const auto res = i2c_.write_byte(static_cast<uint8_t>(pbuf.size()));
        res.is_err()) return Err(Error(res.unwrap_err()));

    for(const uint8_t reg_val : pbuf){
        if(const auto res = i2c_.write_byte(uint8_t(reg_val));
            res.is_err()) return Err(Error(res.unwrap_err()));
    }
    return Ok(pbuf.size());
}

