#include <cstdint>

#include "mavlink_packed_code.hpp"
#include "core/string/view/string_view.hpp"
#include "core/string/view/mut_string_view.hpp"
#include "core/utils/Result.hpp"

#include "mavlink_reflect.hpp"
#include "mavlink_serialize.hpp"
#include <memory>

using namespace ymd;
using namespace ymd::mavlink;




namespace{


using math::fp32;

DEF_MAVLINK_MSG_PROXY(
    HeartbeatMsgProxy, 0,
    DEF_MAVLINK_MSG_MEMBER_PROXY(type,              MavType),
    DEF_MAVLINK_MSG_MEMBER_PROXY(autopilot,         MavAutopilot),
    DEF_MAVLINK_MSG_MEMBER_PROXY(base_mode,         MavModeFlag),
    DEF_MAVLINK_MSG_MEMBER_PROXY(custom_mode,       uint32_t),
    DEF_MAVLINK_MSG_MEMBER_PROXY(system_status,     MavState )
)


// SYS_STATUS (1)
// 系统核心状态（传感器、电池、负载、通信）。
DEF_MAVLINK_MSG_PROXY(
    SysStatusMsgProxy, 1,

    // 传感器在位掩码（0=不存在，1=存在）
    DEF_MAVLINK_MSG_MEMBER_PROXY(onboard_control_sensors_present, MavSysStatusSensor),
    
    // 传感器使能掩码（0=关闭，1=开启）
    DEF_MAVLINK_MSG_MEMBER_PROXY(onboard_control_sensors_enabled, MavSysStatusSensor),

    // 传感器健康掩码（0=故障，1=正常）
    DEF_MAVLINK_MSG_MEMBER_PROXY(onboard_control_sensors_health, MavSysStatusSensor),

    // 主循环最大占用率（0–1000，建议<1000）
    DEF_MAVLINK_MSG_MEMBER_PROXY(load, LoadPercents),

    // 电池电压
    DEF_MAVLINK_MSG_MEMBER_PROXY(voltage_battery, VoltageCode),

    // 电池电流
    DEF_MAVLINK_MSG_MEMBER_PROXY(current_battery, CurrentCode),

    // 剩余电量百分比
    DEF_MAVLINK_MSG_MEMBER_PROXY(battery_remaining, int8_t),

    // 通信丢包率（UART/I2C/SPI/CAN）
    DEF_MAVLINK_MSG_MEMBER_PROXY(drop_rate_comm, uint16_t),

    // 通信错误数
    DEF_MAVLINK_MSG_MEMBER_PROXY(errors_comm, uint16_t),

    // 飞控自定义错误码
    DEF_MAVLINK_MSG_MEMBER_PROXY(errors_count, uint16_t[4]),

    // 扩展传感器在位掩码
    DEF_MAVLINK_MSG_MEMBER_PROXY(onboard_control_sensors_present_extended, uint32_t),

    // 扩展传感器使能掩码
    DEF_MAVLINK_MSG_MEMBER_PROXY(onboard_control_sensors_enabled_extended, uint32_t),

    // 扩展传感器健康掩码
    DEF_MAVLINK_MSG_MEMBER_PROXY(onboard_control_sensors_health_extended, uint32_t)

)



DEF_MAVLINK_MSG_PROXY(
    ParamSetMsgProxy, 23,
    DEF_MAVLINK_MSG_MEMBER_PROXY(target_system,         uint8_t),
    DEF_MAVLINK_MSG_MEMBER_PROXY(target_component,      uint8_t),
    DEF_MAVLINK_MSG_MEMBER_PROXY(param_id,              char[16]),
    DEF_MAVLINK_MSG_MEMBER_PROXY(param_value,           fp32),
    DEF_MAVLINK_MSG_MEMBER_PROXY(param_type,            MavParamType)
)


struct [[nodiscard]] Serializer final{
    using Error = Infallible;

    std::array<uint8_t, 32> buffer;
    size_t ind = 0;

    constexpr Result<void, Error> push_bytes(std::span<const uint8_t> bytes){
        for(size_t i = 0; i < bytes.size(); i++){
            buffer[ind + i] = bytes[i];
        }
        ind += bytes.size();
        return Ok();
    }

    constexpr std::span<const uint8_t> collected_bytes() const {
        return std::span(buffer.data(), ind);
    }

    constexpr size_t length() const {return ind;}
};



[[maybe_unused]] static void test_mavmsgs_serde(){

    {
        static_assert(std::tuple_size_v<std::array<uint8_t, 39>> == 39);
        static_assert(SysStatusMsgProxy<std::array<uint8_t, 39>>::BYTES_SIZE == 39);
        static constexpr auto msg = []{
            SysStatusMsgProxy<std::array<uint8_t, 39>> temp{};
            temp.onboard_control_sensors_present().set([]{
                auto s = MavSysStatusSensor{0};
                s.sensor_3d_gyro().set(1);
                s.sensor_gps().set(1);
                return s;
            }());


            temp.load().set(LoadPercents{42});

            temp.errors_count()[0].set(0x12);
            temp.errors_count()[1].set(0x34);
            temp.errors_count()[2].set(0x56);
            temp.errors_count()[3].set(0x78);
            return temp;
        }();

        constexpr auto onboard_control_sensors_present = msg.onboard_control_sensors_present().get();


        static_assert(onboard_control_sensors_present.sensor_3d_gyro().get() == true);
        static_assert(onboard_control_sensors_present.sensor_absolute_pressure().get() == false);
        static_assert(onboard_control_sensors_present.sensor_gps().get() == true);

        static_assert(msg.load().get().bits == 42);
        static_assert(msg.errors_count()[0].get() == 0x12);
        static_assert(msg.errors_count()[1].get() == 0x34);
        static_assert(msg.errors_count()[2].get() == 0x56);
        static_assert(msg.errors_count()[3].get() == 0x78);

        {

        }
    }

    {
        static constexpr std::array<uint8_t, 8> buf = {
            static_cast<uint8_t>(MavType::Adsb),
            static_cast<uint8_t>(MavAutopilot::Argentum),
            0x11,
            0x12,0x34,0x56,0x78,
            static_cast<uint8_t>(MavState::Active)
        };


        static constexpr auto msg = HeartbeatMsgProxy<std::span<const uint8_t, 8>>
            {std::span<const uint8_t, 8>(buf)};

        static_assert(msg.type().get() == MavType::Adsb);
        static_assert(msg.autopilot().get() == MavAutopilot::Argentum);
        static_assert(msg.base_mode().get().armed().get() == true);
        static_assert(msg.base_mode().get().guided_enabled().get() == true);
        static_assert(msg.custom_mode().get() == 0x78563412);
        static_assert(msg.system_status().get() == MavState::Active);
    }

    {
        static constexpr auto msg = []{
            HeartbeatMsgProxy<std::array<uint8_t, 8>> temp{};
            temp.type().set(MavType::Adsb);
            temp.base_mode().set(MavModeFlag{0x19});
            temp.autopilot().set(MavAutopilot::Argentum);
            temp.custom_mode().set(0x78563412);
            temp.system_status().set(MavState::Active);
            return temp;
        }();

        static_assert(msg.type().get() == MavType::Adsb);
        static_assert(msg.autopilot().get() == MavAutopilot::Argentum);
        static_assert(msg.custom_mode().get() == 0x78563412);
        static_assert(msg.system_status().get() == MavState::Active);

        {
            static constexpr auto srz = [&]{
                Serializer s;
                serialize_msg_v1(s, {
                    .seq = 0x19,
                    .sysid = 0x07,
                    .compid = 0x21
                }, msg).unwrap();
                return s;
            }();

            static_assert(srz.length() == 16);

            static_assert(srz.buffer[0] == 0xfe);
            static_assert(srz.buffer[1] == 0x08);
            static_assert(srz.buffer[2] == 0x19);
            static_assert(srz.buffer[3] == 0x07);
            static_assert(srz.buffer[4] == 0x21);
            static_assert(srz.buffer[5] == 0);

            static_assert(srz.buffer[6] == static_cast<uint8_t>(MavType::Adsb));
            static_assert(srz.buffer[7] == static_cast<uint8_t>(MavAutopilot::Argentum));
            static_assert(srz.buffer[8] == 0x19);
            static_assert(srz.buffer[9] == 0x12);
            static_assert(srz.buffer[10] == 0x34);
            static_assert(srz.buffer[11] == 0x56);
            static_assert(srz.buffer[12] == 0x78);
            static_assert(srz.buffer[13] == static_cast<uint8_t>(MavState::Active));
            static_assert(srz.buffer[14] == 54);
            static_assert(srz.buffer[15] == 40);

        }
    }


    {
        static_assert(ParamSetMsgProxy<std::array<uint8_t, 23>>::BYTES_SIZE == 23);
        static constexpr auto msg = []{
            ParamSetMsgProxy<std::array<uint8_t, 23>> temp{};
            temp.target_system().set(0x14);
            temp.target_component().set(0x51);
            temp.param_value().set(1.73782444e+34f);
            temp.param_id()[0] = 'H';
            temp.param_id()[1] = 'e';
            temp.param_id()[2] = 'l';
            temp.param_id()[3] = 'l';
            temp.param_id()[4] = 'o';
            temp.param_id()[5] = '\0';
            return temp;
        }();

        static_assert(msg.target_system().get() == 0x14);
        static_assert(msg.target_component().get() == 0x51);
        static_assert((float)msg.param_value().get() == 1.73782444e+34f);
        static_assert(msg.param_id().length() == 5);
        static_assert(msg.param_id()[0] == 'H');
        static_assert(msg.param_id()[4] == 'o');


    }

}

}