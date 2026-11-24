#include "bmi160.hpp"
#include "core/debug/debug.hpp"

using namespace ymd;
using namespace ymd::drivers::bmi160;


// #define BMI160_DEBUG_EN
// #define SELFTEST_EN

#ifdef BMI160_DEBUG_EN
#define BMI160_TODO(...) TODO()
#define BMI160_DEBUG(...) DEBUG_PRINTLN(__VA_ARGS__);
#define BMI160_PANIC(...) PANIC{__VA_ARGS__}
#define BMI160_ASSERT(cond, ...) ASSERT{cond, ##__VA_ARGS__}




#define RAISE_ERR(x, ...) ({\
    const auto && __err_check_err = (x);\
    PANIC{#x, ##__VA_ARGS__};\
    __err_check_err;\
})\

#else
#define BMI160_DEBUG(...)
#define BMI160_TODO(...) PANIC_NSRC()
#define BMI160_PANIC(...)  PANIC_NSRC()
#define BMI160_ASSERT(cond, ...) ASSERT_NSRC(cond)


#define RAISE_ERR(x, ...) (x)
#endif

static constexpr size_t MAX_PMU_SETUP_RETRY_TIMES = 60;

#if 0
[[nodiscard]] static constexpr
Option<GyrOdr> from_gyr_odr(const iq16 odr){
    constexpr std::array odr_map = {
        25, 50, 100, 200, 400, 800, 1600, 3200
    };

    auto it = std::lower_bound(odr_map.begin(), odr_map.end(), (odr));

    if (it != odr_map.end()) {
        return Some(GyrOdr( std::distance(odr_map.begin(), it)));
    }
    return None;

}

[[nodiscard]] static constexpr
Option<AccOdr> from_acc_odr(const iq16 odr){
    constexpr std::array odr_map = {
        iq16(25.0/32),
        iq16(25.0/16),
        iq16(25.0/8),
        iq16(25.0/4),
        iq16(25.0/2),
        iq16(25), 
        iq16(50), 
        iq16(100), 
        iq16(200), 
        iq16(400), 
        iq16(800),
        iq16(1600)
    };

    auto it = std::lower_bound(odr_map.begin(), odr_map.end(), (odr));

    if (it != odr_map.end()) {
        return Some(AccOdr(std::distance(odr_map.begin(), it)));
    }
    return None;
}
#endif

IResult<> BMI160::init(const Config & cfg){

    if(const auto res = reset();
        res.is_err()) return res;

    clock::delay(1ms);

    if(const auto res = validate();
        res.is_err()) return res;

    {
        //power up acc
        //向命令寄存器写入0x11,使加速度计处于正常工作模式  
        if(const auto res = set_pmu_mode(PmuType::ACC, PmuMode::NORMAL)		//Acc normal mode
            ;res.is_err()) return res;
        clock::delay(1ms);

        const auto res = retry(MAX_PMU_SETUP_RETRY_TIMES, [this] -> IResult<>{
            if(const auto _res = (get_pmu_mode(PmuType::ACC));
                _res.is_err()) return Err(_res.unwrap_err());
            else if (_res.unwrap() != PmuMode::NORMAL){
                return Err(Error::AccSetupFailed);
            }
            return Ok();
        }, []{clock::delay(1ms);});

        //wait for power up acc
        if(res.is_err()) [[unlikely]]
            return Err(res.unwrap_err());
    }
    
    #ifdef SELFTEST_EN
    if(const auto res = self_test_acc();
        res.is_err()) return res;
    #endif

    {
        //power up gyr
        //向命令寄存器写入0x15,使陀螺仪处于正常工作模式 
        if(const auto res = set_pmu_mode(PmuType::GYR, PmuMode::NORMAL)		//Gro normal mode
            ;res.is_err()) return res;
        clock::delay(1ms);

        //wait for power up gyr

        if(const auto res = retry(MAX_PMU_SETUP_RETRY_TIMES, [this] -> IResult<>{
            if(const auto _res = (get_pmu_mode(PmuType::GYR));
                (_res.is_err())) return Err(_res.unwrap_err());
            else if (_res.unwrap() != PmuMode::NORMAL){
                return Err(Error::GyrSetupFailed);
            }
            return Ok();
        }, []{clock::delay(1ms);}); 
            
        res.is_err()) return Err(res.unwrap_err());
    }

    #ifdef SELFTEST_EN
    if(const auto res = self_test_gyr();
        res.is_err()) return res;
    #endif


    if(const auto res = set_acc_odr(cfg.acc_odr)
        ;res.is_err()) return res;
    if(const auto res = set_acc_fs(cfg.acc_fs)
        ;res.is_err()) return res;

    if(const auto res = set_gyr_odr(cfg.gyr_odr)
        ;res.is_err()) return res;
    if(const auto res = set_gyr_fs(cfg.gyr_fs)
        ;res.is_err()) return res;

    return Ok();
}


IResult<> BMI160::self_test_acc(){
    // page44 2.8.1 
    {
        auto reg = RegCopy(regs_.acc_conf_reg);
        reg.acc_odr = AccOdr::_1600Hz;
        reg.acc_bwp= 2;
        reg.acc_us = 0;
        if(const auto res = write_reg(reg);
            res.is_err()) return res;
    }

    {
        auto reg = RegCopy(regs_.self_test_reg);
        reg.acc_self_test_en = 1;
        if(const auto res = write_reg(reg);
            res.is_err()) return res;
    }

    // https://www.wpgdadatong.com/blog/detail/42050
    // 參考暫存器0x6D， 
    // Enable acc_self_test_amp bit，再改變acc_self_test_sign 和 acc_self_test-enable bits，
    // 致能 self -test 需等待50 ms，後讀取加速度輸出資料分別檢測+X、-X、+Y、 -Y、 +Z、 -Z 的輸出資料，
    // 同一軸的差值需達到下列表列中的標準，才能判斷MEMS 是正常的。
    TODO();

    {
        auto reg = RegCopy(regs_.self_test_reg);
        reg.acc_self_test_en = 0;
        if(const auto res = write_reg(reg);
            res.is_err()) return res;
    }

    if(const auto res = reset();
        res.is_err()) return res;

    clock::delay(1ms);

    return Ok();
}

IResult<> BMI160::self_test_gyr(){

    {
        auto reg = RegCopy(regs_.self_test_reg);
        reg.gyr_self_test_en = 1;
        if(const auto res = write_reg(reg);
            res.is_err()) return res;
    }

    #if 1
    if(const auto res = 
        retry(MAX_PMU_SETUP_RETRY_TIMES, [this] -> IResult<>{
            auto & reg = regs_.status_reg;
            if(const auto _res = (read_reg(reg));
                (_res.is_err())) return Err(_res.unwrap_err());

            if (reg.gyr_self_test_ok != 1){
                return Err(Error::GyrSetupFailed);
            }
            return Ok();
        }, []{clock::delay(1ms);}); 
        
        res.is_err()) return Err(res.unwrap_err());
    #else


    {
        auto & reg = regs_.status_reg;
        if(const auto res = (read_reg(reg));
            (res.is_err())) return Err(res.unwrap_err());
    
        if (reg.gyr_self_test_ok != 1){
            return Err(Error::GyrSetupFailed);
        }
    }

    #endif

    {
        auto reg = RegCopy(regs_.self_test_reg);
        reg.gyr_self_test_en = 1;
        if(const auto res = write_reg(reg);
            res.is_err()) return res;
    }

    return Ok();
}

IResult<> BMI160::update(){
    std::array<int16_t, 6> buf;

    if(const auto res = transport_.read_bulk(regs_.GYR_ADDRESS, buf);
        res.is_err()) return Err(res.unwrap_err());

    regs_.gyr = {buf[0], buf[1], buf[2]};
    regs_.acc = {buf[3], buf[4], buf[5]};

    return Ok();
}

IResult<> BMI160::validate(){
    uint8_t dummy;
    BMI160_DEBUG("validate_start");
    if(const auto res = read_reg(0x7f, dummy);
        res.is_err()) return Err(res.unwrap_err());

    auto reg = Regset::R8_ChipId{};
    if(const auto res = read_reg(reg);
        res.is_err()) return Err(res.unwrap_err());

    if(reg.bits != reg.CORRECT_ID)
        return RAISE_ERR(Err(Error::InvalidChipId), "read id is", reg.bits);

    BMI160_DEBUG("validate_ok");
    return Ok();
}

IResult<> BMI160::reset(){
    if(const auto res = transport_.validate();
        res.is_err()) return Err(res.unwrap_err());
    return write_command(std::bit_cast<uint8_t>(Command::SOFT_RESET));
}


static constexpr size_t accfs_to_ng(const AccFs accfs){
    switch(accfs){
        case AccFs::_2G: return 2;
        case AccFs::_4G: return 4;
        case AccFs::_8G: return 8;
        case AccFs::_16G: return 16;
    }
    return 0;
};

static constexpr size_t gyrfs_to_ndeg(const GyrFs gyrfs){
    switch(gyrfs){
        case GyrFs::_2000deg: return 2000;
        case GyrFs::_1000deg: return 1000;
        case GyrFs::_500deg: return 500;
        case GyrFs::_250deg: return 250;
        case GyrFs::_125deg: return 125;
    }
    return 0;
};

IResult<Acc3i> BMI160::get_acc(){
    
    const auto acc3i = Acc3i{
        .bvalue = {
            regs_.acc.x,
            regs_.acc.y,
            regs_.acc.z
        },
        .halfscale_ng = accfs_to_ng(acc_fs_)
    };
    return Ok(acc3i);
}

IResult<Gyr3i> BMI160::get_gyr(){
    const auto gyr3i = Gyr3i{
        .bvalue = {
            regs_.gyr.x,
            regs_.gyr.y,
            regs_.gyr.z
        },
        .halfscale_ndeg = gyrfs_to_ndeg(gyr_fs_)
    };
    return Ok(gyr3i);
}

IResult<> BMI160::set_pmu_mode(const PmuType pmu, const PmuMode mode){
    const auto cmd = [&] -> uint8_t {
        switch(pmu){
            case PmuType::ACC:
                return(std::bit_cast<uint8_t>(Command::ACC_SET_PMU) | std::bit_cast<uint8_t>(mode));
            case PmuType::GYR:
                return(std::bit_cast<uint8_t>(Command::GYR_SET_PMU) | std::bit_cast<uint8_t>(mode));
            case PmuType::MAG:
                return(std::bit_cast<uint8_t>(Command::MAG_SET_PMU) | std::bit_cast<uint8_t>(mode));
        }
        __builtin_unreachable();
    }();

    return write_command(cmd);
}

IResult<PmuMode> BMI160::get_pmu_mode(const PmuType type){
    auto & reg = regs_.pmu_status_reg;

    if(const auto res = read_reg(reg);
        res.is_err()) return Err(res.unwrap_err());

    switch(type){
        case PmuType::ACC:  return  Ok(PmuMode(reg.acc_pmu_status));
        case PmuType::GYR:  return  Ok(PmuMode(reg.gyr_pmu_status));
        case PmuType::MAG:  return  Ok(PmuMode(reg.mag_pmu_status));
    }

    __builtin_unreachable();
}

IResult<> BMI160::set_acc_odr(const AccOdr odr){
    auto reg = RegCopy(regs_.acc_conf_reg);
    reg.acc_odr = odr;
    reg.acc_bwp = 0b010;
    return write_reg(reg);
}

IResult<> BMI160::set_acc_fs(const AccFs fs){
    auto reg = RegCopy(regs_.acc_fs_reg);
    reg.acc_fs = fs;
    if(const auto res = write_reg(reg);
        res.is_err()) return res;
    acc_fs_ = fs;
    return Ok();
}

IResult<> BMI160::set_gyr_odr(const GyrOdr odr){
    auto reg = RegCopy(regs_.gyr_conf_reg);
    reg.gyr_odr = odr;
    reg.gyr_bwp = 0b010;
    return write_reg(reg);

}
IResult<> BMI160::set_gyr_fs(const GyrFs fs){
    auto reg = RegCopy(regs_.gyr_fs_reg);
    reg.gyr_fs = fs;
    if(const auto res = write_reg(reg);
        res.is_err()) return res;
    gyr_fs_ = fs;
    return Ok();
}

