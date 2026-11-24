#pragma once

//这个驱动已经完成
//这个驱动已经通过测试

#include "core/utils/reg_base.hpp"
#include "core/utils/Result.hpp"
#include "core/utils/Errno.hpp"

#include "hal/conn/i2c/i2cdrv.hpp"



namespace ymd::drivers{

struct ADS7830_Prelude{
    // 1 0 0 1 0 A1 A0
    static constexpr auto DEFAULT_I2C_ADDR = 
        hal::I2cSlaveAddr<7>::from_u7(0b1001000);

    static constexpr size_t CHANNEL_COUNT = 8;

    enum class DeviceErrorKind:uint8_t{
        ChipIdMismatch,
        NoChannelCombination
    };

    DEF_FRIEND_DERIVE_DEBUG(DeviceErrorKind)
    DEF_ERROR_SUMWITH_HALERROR(Error, DeviceErrorKind)

    template<typename T = void>
    using IResult = Result<T, Error>;

    enum class PowerDownSel:uint8_t{
        BetweenConv = 0b00,
        RefOff_AdcOn = 0b01,
        RefOn_AdcOff = 0b10,
        RefOn_AdcOn = 0b11,
    };

    struct [[nodiscard]] ChannelSelection final{
        enum class [[nodiscard]] Kind:uint8_t{
            CH0 = 0,
            CH1,
            CH2,
            CH3,
            CH4,
            CH5,
            CH6,
            CH7,
            COM,
        };

        using enum Kind;

        constexpr ChannelSelection(Kind kind):kind_(kind){}

        [[nodiscard]] static constexpr Option<ChannelSelection> from_nth(uint8_t nth){
            if(nth >= 8) return None;
            return Some(ChannelSelection(std::bit_cast<Kind>(nth)));
        }

        [[nodiscard]] constexpr Kind kind() const noexcept {
            return kind_;
        }

        [[nodiscard]] constexpr bool operator == (ChannelSelection const & rhs) const noexcept {
            return kind_ == rhs.kind_;
        }

        [[nodiscard]] constexpr bool operator == (Kind kind) const noexcept {
            return kind_ == kind;
        }
    private:
        Kind kind_;
    };

    enum class [[nodiscard]] PsKind:uint8_t{
        P0N1 = 0b0000,
        P2N3 = 0b0001,
        P4N5 = 0b0010,
        P6N7 = 0b0011,

        P1N0 = 0b0100,
        P3N2 = 0b0101,
        P5N4 = 0b0110,
        P7N6 = 0b0111,

        P0NC = 0b1000,
        P2NC = 0b1001,
        P4NC = 0b1010,
        P6NC = 0b1011,

        P1NC  = 0b1100,
        P3NC  = 0b1101,
        P5NC  = 0b1110,
        P7NC  = 0b1111,
    };

    static constexpr auto map = std::to_array<
        std::pair<std::pair<ChannelSelection::Kind, ChannelSelection::Kind>, PsKind>>({
        std::make_pair(std::make_pair(ChannelSelection::CH0, ChannelSelection::CH1), PsKind::P0N1),
        std::make_pair(std::make_pair(ChannelSelection::CH2, ChannelSelection::CH3), PsKind::P2N3),
        std::make_pair(std::make_pair(ChannelSelection::CH4, ChannelSelection::CH5), PsKind::P4N5),
        std::make_pair(std::make_pair(ChannelSelection::CH6, ChannelSelection::CH7), PsKind::P6N7),
        std::make_pair(std::make_pair(ChannelSelection::CH1, ChannelSelection::CH0), PsKind::P1N0),
        std::make_pair(std::make_pair(ChannelSelection::CH3, ChannelSelection::CH2), PsKind::P3N2),
        std::make_pair(std::make_pair(ChannelSelection::CH5, ChannelSelection::CH4), PsKind::P5N4),
        std::make_pair(std::make_pair(ChannelSelection::CH7, ChannelSelection::CH6), PsKind::P7N6),
        std::make_pair(std::make_pair(ChannelSelection::CH0, ChannelSelection::COM), PsKind::P0NC),
        std::make_pair(std::make_pair(ChannelSelection::CH2, ChannelSelection::COM), PsKind::P2NC),
        std::make_pair(std::make_pair(ChannelSelection::CH4, ChannelSelection::COM), PsKind::P4NC),
        std::make_pair(std::make_pair(ChannelSelection::CH6, ChannelSelection::COM), PsKind::P6NC),
        std::make_pair(std::make_pair(ChannelSelection::CH1, ChannelSelection::COM), PsKind::P1NC),
        std::make_pair(std::make_pair(ChannelSelection::CH3, ChannelSelection::COM), PsKind::P3NC),
        std::make_pair(std::make_pair(ChannelSelection::CH5, ChannelSelection::COM), PsKind::P5NC),
        std::make_pair(std::make_pair(ChannelSelection::CH7, ChannelSelection::COM), PsKind::P7NC),
    });

    [[nodiscard]] static constexpr Option<PsKind> posneg2kind(
        const ChannelSelection pos,
        const ChannelSelection neg
    ){
        for(const auto & [key, value] : map){
            const auto [p, n] = key;
            if((p == pos) and (n == neg)) return Some(value);
        }
        return None;
    }

    struct [[nodiscard]] PairSelection final{
    public:
        using Kind = PsKind;

        constexpr PairSelection(const Kind kind):
            kind_(kind){;}

        [[nodiscard]] static constexpr Option<PairSelection> 
            from_pos(
            const ChannelSelection pos){
            return from_pos_and_neg(pos, ChannelSelection::COM);
        }

        [[nodiscard]] static constexpr Option<PairSelection> 
            from_pos_and_neg(
            const ChannelSelection pos, 
            const ChannelSelection neg
        ){
            return posneg2kind(pos, neg).
                map([](const Kind kind){return PairSelection(kind);});
        }

        [[nodiscard]] constexpr Kind kind() const noexcept {return kind_;};
    private:
        Kind kind_;
    };



    struct [[nodiscard]] CommandByte final{
        const uint8_t __resv__:2 = 0;
        const PowerDownSel pd:2;
        const PairSelection::Kind sel:4;

        [[nodiscard]] constexpr uint8_t to_u8() const noexcept {
            return std::bit_cast<uint8_t>(*this);
        }
    };


    struct [[nodiscard]] ConvResult final{
        uint8_t bits;

        constexpr uint8_t to_u8() const noexcept {
            return bits;
        }
    };
};

class ADS7830_Transport final:
    public ADS7830_Prelude{
public:
    ADS7830_Transport(const hal::I2cDrv & i2c_drv):
        i2c_drv_(i2c_drv){;}

    ADS7830_Transport(hal::I2cDrv && i2c_drv):
        i2c_drv_(std::move(i2c_drv)){;}

    IResult<ConvResult> fs_read(const CommandByte cmd){
        ConvResult ret;
        if(const auto res = i2c_drv_.read_reg(
            cmd.to_u8(),
            ret.bits
        ); res.is_err()) return Err(res.unwrap_err());

        return Ok(ret);
    }
private:
    hal::I2cDrv i2c_drv_;
};


}