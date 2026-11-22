#pragma once

#include "core/utils/reg_base.hpp"

#include "hal/media/dvp/dvp.hpp"
#include "primitive/image/image.hpp"
#include "core/utils/Errno.hpp"
#include "hal/conn/sccb/sccb_drv.hpp"

namespace ymd::drivers{

class OV2640{
public:
    enum class DeviceErrorKind{

    };

    DEF_ERROR_SUMWITH_HALERROR(Error, DeviceErrorKind)
    template<typename T = void>
    using IResult = Result<T, Error>;

    static constexpr auto DEFAULT_I2C_ADDR = hal::I2cSlaveAddr<7>::from_u7(0x5c);
    static constexpr math::Vec2i CAMERA_SIZE = {160, 120};
    explicit OV2640(hal::SccbDrv & sccb_drv):
        sccb_drv_(sccb_drv){;}
    explicit OV2640(hal::SccbDrv && sccb_drv):
        sccb_drv_(std::move(sccb_drv)){;}
    explicit OV2640(
        Some<hal::I2cBase *> i2c, 
        const hal::I2cSlaveAddr<7> i2c_addr = DEFAULT_I2C_ADDR
    ):
        OV2640(hal::SccbDrv{i2c, i2c_addr}){;}

    IResult<> init();

    IResult<> validate();

private:

    hal::SccbDrv sccb_drv_;
};


}