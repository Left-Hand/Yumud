#pragma once

#include "bmi160_prelude.hpp"


namespace ymd{

struct [[nodiscard]] Acc3i final{
    math::Vec3<int32_t> bvalue;
    uint32_t halfscale_ng;
};

struct [[nodiscard]] Gyr3i final{
    math::Vec3<int32_t> bvalue;
    uint32_t halfscale_ndeg;
};

}

namespace ymd::drivers::bmi160{
class BMI160 final{
public:
    using Self = BMI160;
    using Error = bmi160::Error;

    static constexpr auto DEFAULT_ACC_FS = AccFs::_2G;
    static constexpr auto DEFAULT_GYR_FS = GyrFs::_1000deg;


    explicit BMI160(const hal::SpiDrv & spi_drv):
        transport_(spi_drv){;}
    explicit BMI160(hal::SpiDrv && spi_drv):
        transport_(std::move(spi_drv)){;}
    explicit BMI160(Some<hal::Spi *> spi, const hal::SpiSlaveRank rank):
        transport_(hal::SpiDrv(spi, rank)){;}

    explicit BMI160(
        Some<hal::I2cBase *> i2c, 
        const hal::I2cSlaveAddr<7> i2c_addr = DEFAULT_I2C_ADDR
    ):
        transport_(i2c, i2c_addr){;}


    struct [[nodiscard]] Config{
        AccOdr acc_odr;
        AccFs acc_fs;
        GyrOdr gyr_odr;
        GyrFs gyr_fs;

        static constexpr Config from_default(){
            return Config{
                .acc_odr = AccOdr::_200Hz,
                .acc_fs = DEFAULT_ACC_FS,
                .gyr_odr = GyrOdr::_200Hz,
                .gyr_fs = DEFAULT_GYR_FS
            };
        }
    };

    IResult<> init(const Config & cfg);
    IResult<> update();
    IResult<> validate();
    IResult<> reset();
    
    IResult<> set_acc_odr(const AccOdr odr);
    IResult<> set_acc_fs(const AccFs fs);
    IResult<> set_gyr_odr(const GyrOdr odr);
    IResult<> set_gyr_fs(const GyrFs fs);
    IResult<> set_pmu_mode(const PmuType pmu, const PmuMode mode);

    IResult<PmuMode> get_pmu_mode(const PmuType pmu);

    IResult<Acc3i> get_acc();
    IResult<Gyr3i> get_gyr();

private:
    BoschImu_Transport transport_;
    Regset regs_;

    AccFs acc_fs_ = DEFAULT_ACC_FS;
    GyrFs gyr_fs_ = DEFAULT_GYR_FS;

    IResult<> write_command(uint8_t cmd){
        return transport_.write_command(std::bit_cast<uint8_t>(cmd));
    }

    template<typename T>
    IResult<> write_reg(const RegCopy<T> & reg){
        return transport_.write_reg(reg);
    }

    template<typename T>
    IResult<> read_reg(T & reg){
        return transport_.read_reg(reg);
    }

    template<typename T>
    IResult<> read_reg(const uint8_t addr, T & data){
        return transport_.read_reg(addr, data);
    }

    IResult<> self_test_acc();
    IResult<> self_test_gyr();

};

}
