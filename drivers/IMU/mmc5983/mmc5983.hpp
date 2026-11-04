#pragma once

// 相当优秀的磁力计 调整好一点不带漂

// 这个驱动已经完成编写
// 这个驱动已经完成测试

// 参考来源：
// https://www.memsic.com/Public/Uploads/uploadfile/files/20220119/MMC5983MADatasheetRevA.pdf
// https://github.com/kriswiner/MMC5983MA/blob/master/LSM6DSM_MMC5983MA_LPS22HB_Dragonfly/MMC5983MA.cpp

//  * 注意：本实现为完全原创，未使用上述项目的任何代码。
//  * 参考仅用于理解问题领域，未复制任何具体实现。

#include "mmc5983_prelude.hpp"


// The MMC5983MA is an AEC-Q100 qualified complete 3-axis magnetic sensor with on-chip 
// signal processing and integrated I2C/SPI bus suitable for use in automotive applications.
// Couple with the LSM6DSM accel/gyro and LPS22HB barometer the system provides a compact and
// accurate absolute orientation estimation engine.

namespace ymd::drivers{


class MMC5983:
    public MMC5983_Prelude{
public:
    struct [[nodiscard]] Config{
        PrdSet prd_set;
        BandWidth bandwidth;
        Odr datarate;

        static constexpr Config from_default() {
            return Config{
                .prd_set = PrdSet::_100,
                .bandwidth = BandWidth::_200Hz,
                .datarate = Odr::_200Hz
            };
        }
    };

    explicit MMC5983(const hal::I2cDrv & i2c_drv):
        transport_(i2c_drv){;}

    explicit MMC5983(hal::I2cDrv && i2c_drv):
        transport_(std::move(i2c_drv)){;}

    explicit MMC5983(
        Some<hal::I2cBase *> i2c, 
        const hal::I2cSlaveAddr<7> i2c_addr = DEFAULT_I2C_ADDR
    ):
        transport_(hal::I2cDrv{i2c, i2c_addr}){;}

    explicit MMC5983(const hal::SpiDrv & spi_drv):
        transport_(spi_drv){;}

    explicit MMC5983(Some<hal::Spi *> spi, const hal::SpiSlaveRank rank):
        transport_(hal::SpiDrv{spi, rank}){;}

    IResult<> init(const Config & cfg);
    IResult<> validate();
    IResult<> update();
    IResult<> reset();

    IResult<> set_odr(const Odr odr);
    IResult<> set_bandwidth(const BandWidth bw);
    IResult<> enable_x(const Enable en);
    IResult<> enable_yz(const Enable en);
    
    IResult<math::Vec3<iq24>> read_mag();
    IResult<iq16> read_temp();
    
    IResult<bool> is_mag_meas_done();
    IResult<bool> is_temp_meas_done();
    
    IResult<> set_prd_mag_set(const PrdSet prdset);
    IResult<> enable_mag_set(const Enable en);
    IResult<> enable_mag_reset(const Enable en);
    IResult<math::Vec3<iq24>> do_mag_set();
    IResult<math::Vec3<iq24>> do_mag_reset();
    IResult<> enable_auto_mag_sr(const Enable en);
    
    IResult<> enable_mag_meas(const Enable en);
    IResult<> enable_temp_meas(const Enable en);
private:    
    using Transport = MMC5983_Transport;
    Transport transport_;
    MMC5983_Regs regs_ = {};

    template<typename T>
    IResult<> write_reg(const RegCopy<T> & reg){
        const auto res = transport_.write_reg(T::REG_ADDR, reg.to_bits());
        if(res.is_err()) return Err(res.unwrap_err());
        reg.commit_changes();
        return res;
    }

    template<typename T>
    IResult<> read_reg(T & reg){
        return transport_.read_reg(T::REG_ADDR, reg.as_bits_mut());
    }

    IResult<> read_bulk(const uint8_t reg_addr, std::span<uint8_t> pbuf){
        return transport_.read_bulk(reg_addr, pbuf);
    }

};

}