#pragma once

#include "core/utils/reg_base.hpp"
#include "core/utils/Result.hpp"
#include "core/utils/Errno.hpp"
#include "core/utils/Option.hpp"

#include "hal/conn/i2c/i2cdrv.hpp"



namespace ymd::drivers{


struct ADS111X_Prelude{

    enum class DeviceErrorKind:uint8_t{

    };

    DEF_ERROR_SUMWITH_HALERROR(Error, DeviceErrorKind)
    DEF_FRIEND_DERIVE_DEBUG(DeviceErrorKind)

    using RegAddr = uint8_t;

    // ADDR PIN CONNECTION SLAVE ADDRESS
    // GND 1001000
    // VDD 1001001
    // SDA 1001010
    // SCL 1001011
    static constexpr auto DEFAULT_I2C_ADDR = hal::I2cSlaveAddr<7>::from_u7(0b1001000);

    template<typename T = void>
    using IResult = Result<T, Error>;

    enum class Package:uint8_t{
        ADS1113,
        ADS1114,
        ADS1115
    };

    enum class DataRate:uint8_t{
        _8 = 0b000,
        _16, _32, _64, _128, _250, _475, _860
    };

    enum class MUX:uint8_t{
        P0N1 = 0, P0N3, P1N3, P2N3, P0NG, P1NG, P2NG, P3NG
    };

    enum class PGA:uint8_t{
        _6_144V = 0, _4_096V, _2_048V, _1_024V, _0_512V, _0_256V
    };

    

    struct [[nodiscard]] ConfigBuilder{

        static constexpr Option<MUX> single_end(const size_t N){
            switch(N){
                case 0: return Some(MUX::P0NG);
                case 1: return Some(MUX::P1NG);
                case 2: return Some(MUX::P2NG);
                case 3: return Some(MUX::P3NG);
            }
            return None;
        }

        static constexpr Option<MUX> differential(const size_t P, const size_t N){

            constexpr std::array mappings{
                std::tuple{0UL,1UL,MUX::P0N1},
                std::tuple{0UL,3UL,MUX::P0N3},
                std::tuple{1UL,3UL,MUX::P1N3},
                std::tuple{2UL,3UL,MUX::P2N3}
            };
        
            // 使用范围遍历+模式匹配
            for (const auto& [valid_P, valid_N, mux_val] : mappings) {
                if (P == valid_P && N == valid_N) {
                    return Some(mux_val);
                }
            }
            return None;
        }

        static constexpr Option<DataRate> datarate(const size_t dr){
            switch(dr){
                case 8: return Some(DataRate::_8);
                case 16: return Some(DataRate::_16);
                case 32: return Some(DataRate::_32);
                case 64: return Some(DataRate::_64);
                case 128: return Some(DataRate::_128);
                case 250: return Some(DataRate::_250);
                case 475: return Some(DataRate::_475);
                case 860: return Some(DataRate::_860);
            }
            return None;
        }
    };

};

struct ADS111X_Regs:public ADS111X_Prelude{ 

    struct R16_Conversion:public Reg16{
        static constexpr RegAddr REG_ADDR = 0b00; 
        int16_t bits;
    };

    struct R16_Config:public Reg16{
        static constexpr RegAddr REG_ADDR = 0b01; 


        uint16_t comp_que:2;
        uint16_t comp_latch:1;
        uint16_t comp_pol:1;

        uint16_t comp_mode_is_window:1;
        uint16_t datarate:3;

        uint16_t oneshot_en:1;
        uint16_t pga:3;

        uint16_t mux:3;
        uint16_t busy:1;
    };

    struct R16_LowThresh:public Reg16{
        static constexpr RegAddr REG_ADDR = 0b10;
        int16_t bits;
    };

    struct R16_HighThresh:public Reg16{
        static constexpr RegAddr REG_ADDR = 0b11; 
        int16_t bits;
    };

    R16_Conversion conversion_reg = {};
    R16_Config config_reg = {};
    R16_LowThresh low_thresh_reg = {};
    R16_HighThresh high_thresh_reg = {};
};

};