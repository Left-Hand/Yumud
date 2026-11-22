#pragma once

#include "core/math/realmath.hpp"
#include "core/stream/buf_stream.hpp"
#include "core/utils/Result.hpp"
#include "core/utils/Errno.hpp"
#include "core/tmp/reflect/enum.hpp"

#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/conn/i2c/i2cdrv.hpp"

#include "middlewares/algebra/regions/range2.hpp"



namespace ymd::robots::yahboom{

struct YahboomQuatMotorDriver_Prelude{
    enum class DeviceErrorKind{

    };


    DEF_ERROR_SUMWITH_HALERROR(Error, DeviceErrorKind)

    template<typename T = void>
    using IResult = Result<T, Error>;
};

struct YahboomQuatMotorDriver_Uart final:
    public YahboomQuatMotorDriver_Prelude{
    static constexpr size_t MAX_BUF_SIZE = 32;

    YahboomQuatMotorDriver_Uart(Some<hal::Uart *> && uart) :
        uart_(uart.deref())
    {
        // reconf(cfg);
    }

    enum class MotorType:uint8_t{
        _520,
        _310,
        TT_Encoder,
        TT_Without_Encoder
    };

    void set_motor_type(MotorType type){
        send_var("mtype", std::bit_cast<uint8_t>(type));
    }

    void set_dead_zone(const uint16_t dead_zone){
        send_var("deadzone", dead_zone);
    }

    void set_deduction(const uint16_t deduction){
        send_var("mline", deduction);
    }

    void set_wheel_radius_mm(const uint16_t radius_mm){
        send_var("wdiameter", radius_mm);
    }

    void set_pid(const iq16 kp, const iq16 ki, const iq16 kd){
        send_var("MPID", kp, ki, kd);
    }

    void refactory(){
        send_var("flash_reset");
    }

    void set_speed(const std::array<int16_t, 4> speed){
        send_var("spd", speed[0], speed[1], speed[2], speed[3]);
    }

    void set_pwm(const std::array<uint16_t, 4> pwm){
        send_var("pwm", pwm[0], pwm[1], pwm[2], pwm[3]);
    }
private:
    template<typename ... Args>
    void send_var(StringView name, Args && ... args){
        std::array<uint8_t, MAX_BUF_SIZE> buf;
        auto bs = BufStream(std::span(buf));
        bs.build_config()
            .set_eps(2)
            .set_splitter(",")
            .finalize();

        bs << '$' << name;

        if constexpr (sizeof...(args)) {
            bs << ':';
            bs.prints(std::forward<Args>(args)...);
        }

        bs << '#';

        send_line((bs).collected_str());
    }

    void send_line(const StringView line){
        (void)uart_.try_write_bytes(line.as_uchars());
    }

    hal::Uart & uart_;

};


}
