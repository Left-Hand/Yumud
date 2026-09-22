#include "../jvci_primitive.hpp"
#include "../jvci_api_facade.hpp"
#include "core/math/realmath.hpp"

using namespace ymd;
using namespace ymd::robots::jvci;


namespace {

// 测试强类型转换
[[maybe_unused]] static void test_newtype() {
    {
        // PositionCode 正值测试
        static constexpr auto p1 = PositionCode::from_degrees(360.5f);
        static_assert(std::abs(p1.to_degrees() - 360.5f) < 0.01f);
    }
    {
        // PositionCode 负值测试
        static constexpr auto p2 = PositionCode::from_degrees(-114.514f);
        static_assert(std::abs(p2.to_degrees() - (-114.514f)) < 0.01f);
    }


    {
        // SpeedCode 正值测试
        static constexpr auto s1 = SpeedCode::from_rpm_bounded(500.23f);
        static constexpr auto s2 = SpeedCode::from_rpm_bounded(500.23_iq16);
        static constexpr auto s3 = SpeedCode::from_rpm_bounded(9999.23_iq16);

        static_assert(std::abs(s1.to_rpm<float>() - 500.23f) < 0.02f);
        static_assert(std::abs(s2.to_rpm<float>() - 500.23f) < 0.02f);
        static_assert(std::abs(s3.to_rpm<float>() - 9999.23f) < 0.02f);

        static_assert(std::abs(s1.to_rpm<iq16>() - 500.23_iq16) < 0.02_iq16);
        static_assert(std::abs(s2.to_rpm<iq16>() - 500.23_iq16) < 0.02_iq16);
        static_assert(std::abs(s3.to_rpm<iq16>() - 9999.23_iq16) < 0.02_iq16);
    }

    {
        // SpeedCode 正值测试
        static constexpr auto s1 = SpeedCode::from_tps_bounded(1.0_iq16);
        static constexpr auto s2 = SpeedCode::from_tps_bounded(iq16(500.23 / 60));
        static constexpr auto s3 = SpeedCode::from_tps_bounded(iq16(9999.23 / 60));

        static_assert(s1.bits == SpeedCode::from_tps_bounded(1.0_iq24).bits);
        static_assert(std::abs(s1.to_tps<float>() - 1.00f) < 0.02f);
        static_assert(std::abs(s2.to_tps<float>() - 500.23f / 60) < 0.02f);
        static_assert(std::abs(s3.to_tps<float>() - 9999.23f / 60) < 0.02f);
    }


    {
        // SpeedCode 负值测试
        static constexpr auto s1 = SpeedCode::from_rpm_bounded(-500.23f);
        static constexpr auto s2 = SpeedCode::from_rpm_bounded(-500.23_iq16);
        static constexpr auto s3 = SpeedCode::from_rpm_bounded(-9999.23_iq16);
        static_assert(std::abs(s1.to_rpm<float>() - (-500.23f)) < 0.02f);
        static_assert(std::abs(s2.to_rpm<float>() - (-500.23f)) < 0.02f);
        static_assert(std::abs(s3.to_rpm<float>() - -9999.23f) < 0.02f);
    }


    {
        // BusbarVoltageCode 测试
        static constexpr auto v1 = BusbarVoltageCode::from_volt(12.3f);
        static_assert(std::abs(v1.to_volt() - 12.3f) < 0.01f);
    }
    {
        // TorqueCode 测试
        static constexpr auto t1 = TorqueCode::from_newton_meter_bounded(0.2f);
        static_assert(std::abs(t1.to_newton_meter() - 0.2f) < 0.01f);
    }
}

}


