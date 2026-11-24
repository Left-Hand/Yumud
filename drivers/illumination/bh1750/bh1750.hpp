#pragma once

#include "primitive/arithmetic/fraction.hpp"

#include "core/utils/Result.hpp"
#include "core/utils/Errno.hpp"

#include "hal/conn/i2c/i2cdrv.hpp"

namespace ymd::drivers{


struct BH1750_Prelude{
public:
    enum class [[nodiscard]] Mode:uint8_t{
        HMode = 0,
        HMode2 = 1,
        LMode = 3
    };

    enum class [[nodiscard]] DeviceErrorKind{

    };

    DEF_ERROR_SUMWITH_HALERROR(Error, DeviceErrorKind)

    template<typename T = void>
    using IResult = Result<T, Error>;
};

class BH1750 final:public BH1750_Prelude{
public:
    explicit BH1750(const hal::I2cDrv & i2c_drv):
        i2c_drv_(i2c_drv){;}
    explicit BH1750(hal::I2cDrv && i2c_drv):
        i2c_drv_(std::move(i2c_drv)){;}

    IResult<> power_down(){
        return send_command(Command::PowerDown);
    }

    IResult<> reset(){
        return send_command(Command::Reset);
    }

    void set_mode(const Mode mode){
        current_mode_ = mode;
    }

    void enable_continuous(const Enable en){
        cont_en_ = (en == EN);
    }

    IResult<> start_conv();

    IResult<> change_measure_time(const uint16_t ms);

    IResult<uint32_t> get_lx();

private:
    hal::I2cDrv i2c_drv_;

    enum class Command:uint8_t{
        PowerDown = 0,
        PowerOn = 1,
        Reset = 7,
        ChangeMeasureTimeH = 0x40,
        ChangeMeasureTimeL = 0x60,
    };

    Fraction<int> lsb = {
        .num = 69,
        .den = 69
    };

    Mode current_mode_ = Mode::LMode;
    bool cont_en_ = false;

    IResult<> send_command(const uint8_t cmd);
    IResult<> send_command(const Command cmd){
        return send_command(std::bit_cast<uint8_t>(cmd));
    }

};

};