#include "../hightorque_primitive.hpp"
#include "../hightorque_slots.hpp"
#include "../hightorque_serialize.hpp"

#include <compare>

using namespace ymd;
using namespace robots::hightorque;

using namespace utils;

static constexpr bool is_nearly_equal(float a, float b, float epsilon = 0.0001f){
    return std::abs(a - b) < epsilon;
}


namespace {



static_assert(element_type_v<uint8_t> == ElementType::B1);
static_assert(element_type_v<uint16_t> == ElementType::B2);
static_assert(element_type_v<uint32_t> == ElementType::B4);
static_assert(element_type_v<float> == ElementType::Fp32);
static_assert(element_type_v<CurrentCode> == ElementType::B2);
static_assert(element_type_v<PositionCode> == ElementType::B2);

static_assert(PositionCode::try_from_angle(Angular<iq16>::from_turns(0.5_iq16)).unwrap().bits == 5000);
static_assert(PositionCode::try_from_angle(Angular<iq16>::from_turns(0.25_iq16)).unwrap().bits == 2500);
static_assert(PositionCode{.bits = 32767}.bits == 0x7fff);


static_assert(common_element_type_v<int16_t, int16_t> == ElementType::B2);
static_assert(common_element_type_v<int8_t, int8_t> == ElementType::B1);
static_assert(common_element_type_v<PositionCode, SpeedCode> == ElementType::B2);

static_assert(make_slot_specifier<SpeedCode, PositionCode, TorqueCode>(SlotCommand::Write).to_bits() == 0x07);


[[maybe_unused]] static void test_ser(){
    {
        // 1.2.1 普通模式 (位置和速度不能同时控制)
        constexpr auto bytes = []{
            std::array<uint8_t, 8> buf;
            SlotFiller{
                SlotCommand::Write, 
                RegAddr{0x07}
            }.fill_bytes_with_elements(
                std::span(buf), 
                PositionCode{0},
                SpeedCode::nil(),
                TorqueCode{0}
            );

            return buf;
        }();

        static_assert(bytes[0] == 0x07);
        static_assert(bytes[1] == 0x07);
        static_assert(bytes[2] == 0x00);
        static_assert(bytes[3] == 0x00);
        static_assert(bytes[4] == 0x00);
        static_assert(bytes[5] == 0x80);
        static_assert(bytes[6] == 0x00);
        static_assert(bytes[7] == 0x00);
    }

    {
        // 1.2.2 力矩模式
        constexpr auto bytes = []{
            std::array<uint8_t, 4> buf;
            SlotFiller{
                SlotCommand::Write, 
                RegAddr{0x13}
            }.fill_bytes_with_elements(
                std::span(buf), 
                TorqueCode{0}
            );

            return buf;
        }();

        static_assert(bytes[0] == 0x05);
        static_assert(bytes[1] == 0x13);
        static_assert(bytes[2] == 0x00);
        static_assert(bytes[3] == 0x00);
    }

    {
        // 1.2.3 位置速度最大力矩模式
        constexpr auto bytes = []{
            std::array<uint8_t, 8> buf;
            SlotFiller{
                SlotCommand::Write, 
                RegAddr{0x35}
            }.fill_bytes_with_elements(
                std::span(buf), 
                PositionCode::try_from_angle(Angular<iq16>::from_turns(0.5_iq16)).unwrap(),
                SpeedCode{0},
                TorqueCode{0}
            );

            return buf;
        }();

        static_assert(bytes[0] == 0x07);
        static_assert(bytes[1] == 0x35);
        static_assert(bytes[2] == 5000 % 256);
        static_assert(bytes[3] == 5000 / 256);
        static_assert(bytes[4] == 0x00);
        static_assert(bytes[5] == 0x00);
        static_assert(bytes[6] == 0x00);
        static_assert(bytes[7] == 0x00);
    }



    {
        constexpr auto bytes = []{
            std::array<uint8_t, 3> buf;
            SlotFiller{
                SlotCommand::Write, 
                RegAddr{0x00}

            }.fill_bytes_with_elements(
                std::span(buf), 
                Mode::DqVoltage
            );

            return buf;
        }();

        static_assert(bytes[0] == 0x01);
        static_assert(bytes[1] == 0x00);
        static_assert(bytes[2] == static_cast<uint8_t>(Mode::DqVoltage));
    }


    {
        constexpr auto bytes = []{
            std::array<uint8_t, 3> buf;
            SlotFiller{
                SlotCommand::Write, 
                RegAddr{0x00}

            }.fill_bytes_with_elements(
                std::span(buf), 
                Mode::DqCurrent
            );

            return buf;
        }();

        static_assert(bytes[0] == 0x01);
        static_assert(bytes[1] == 0x00);
        static_assert(bytes[2] == static_cast<uint8_t>(Mode::DqCurrent));
    }
}
}