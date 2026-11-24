#pragma once

#include "drv8323r_prelude.hpp"

namespace ymd::drivers::drv8323{

    
struct DRV832X_Regs:public DRV832X_Prelude{
    struct [[nodiscard]] R16_Status1:public Reg16{
        static constexpr RegAddr REG_ADDR = RegAddr{0x00};

        Status1 status;
    }DEF_R16(status1_reg)

    struct [[nodiscard]] R16_Status2:public Reg16{
        static constexpr RegAddr REG_ADDR = RegAddr{0x01};

        Status2 status;
    }DEF_R16(status2_reg)

    struct [[nodiscard]] R16_Ctrl1:public Reg16{
        static constexpr RegAddr REG_ADDR = RegAddr{0x02};

        uint16_t clr_flt:1;
        uint16_t brake:1;
        uint16_t coast:1;
        uint16_t pwm1_dir:1;
        uint16_t pwm1_com:1;
        PwmMode pwm_mode:2;
        uint16_t otw_rep:1;
        uint16_t dis_gdf:1;
        uint16_t dis_cpuv:1;

        uint16_t __resv__:6;
    }DEF_R16(ctrl1_reg)

    struct [[nodiscard]] R16_GateDriveHs:public Reg16{
        static constexpr RegAddr REG_ADDR = RegAddr{0x03};

        IDriveN idrive_n_hs:4;
        IDriveP idrive_p_hs:4;
        uint16_t lock:3;

        uint16_t __resv__:5;
    }DEF_R16(gate_drv_hs_reg)

    struct [[nodiscard]] R16_GateDriveLs:public Reg16{
        static constexpr RegAddr REG_ADDR = RegAddr{0x04};

        IDriveN idrive_n_ls:4;
        IDriveP idrive_p_ls:4;
        PeakDriveTime tdrive:2;
        uint16_t cbc:1;

        uint16_t __resv__:5;
    }DEF_R16(gate_drv_ls_reg)

    struct [[nodiscard]] R16_OcpCtrl:public Reg16{
        static constexpr RegAddr REG_ADDR = RegAddr{0x05};

        VdsLevel vds_lvl:4;
        OcpDeglitchTime ocp_deg:2;
        OcpMode ocp_mode:2;
        Deadzone dead_time:2;
        uint16_t tretry:1;

        uint16_t __resv__:5;
    }DEF_R16(ocp_ctrl_reg)

    struct [[nodiscard]] R16_CsaCtrl{
        static constexpr RegAddr REG_ADDR = RegAddr{0x06};

        SenseLevel sen_lvl:2;
        uint16_t csa_cal_c:1;
        uint16_t csa_cal_b:1;
        uint16_t csa_cal_a:1;
        uint16_t dis_sen:1;
        uint16_t csa_gain:2;
        uint16_t ls_ref:1;
        uint16_t vref_div:1;
        uint16_t csa_fet:1;

        uint16_t __resv__:5;
    }DEF_R16(csa_ctrl_reg)

};


class DRV8323R_Transport final:public DRV832X_Prelude{
public:
    explicit DRV8323R_Transport(const hal::SpiDrv & spi_drv):
        spi_drv_(spi_drv){;}
    explicit DRV8323R_Transport(hal::SpiDrv && spi_drv):
        spi_drv_(std::move(spi_drv)){;}
    explicit DRV8323R_Transport(Some<hal::Spi *> spi, const hal::SpiSlaveRank rank):
        spi_drv_(hal::SpiDrv(spi, rank)){;}

    IResult<> write_reg(const RegAddr reg_addr, const uint16_t reg_val);
    IResult<> read_reg(const RegAddr reg_addr, uint16_t & reg_val);
private:
    hal::SpiDrv spi_drv_;
};


class DRV8323R final:public DRV832X_Prelude{
public:
    explicit DRV8323R(const hal::SpiDrv & spi_drv):
        transport_(spi_drv){;}
    explicit DRV8323R(hal::SpiDrv && spi_drv):
        transport_(std::move(spi_drv)){;}
    explicit DRV8323R(Some<hal::Spi *> spi, const hal::SpiSlaveRank rank):
        transport_(hal::SpiDrv(spi, rank)){;}


    IResult<> init(const Config & cfg);
    IResult<> reconf(const Config & cfg);

    IResult<> set_peak_current(const PeakCurrent peak_current);
    IResult<> set_ocp_mode(const OcpMode ocp_mode);
    IResult<> set_gain(const Gain gain);
    IResult<> enable_pwm3(const Enable en);

    IResult<> set_drive_hs(const IDriveP drive_p, const IDriveN drive_n);
    IResult<> set_drive_ls(const IDriveP drive_p, const IDriveN drive_n);
    IResult<> set_drive_time(const PeakDriveTime ptime);

    IResult<Status1> get_status1();
    IResult<Status2> get_status2();
private:
    using Transport = DRV8323R_Transport;
    Transport transport_;
    DRV832X_Regs regs_;


    template<typename T>
    IResult<> write_reg(const RegCopy<T> & reg){
        if(const auto res = transport_.write_reg(T::REG_ADDR, reg.to_bits());
            res.is_err()) return Err(res.unwrap_err());
        reg.commit_changes();
        return Ok();
    }


    template<typename T>
    IResult<> read_reg(T & reg){
        return transport_.read_reg(T::REG_ADDR, reg.as_bits_mut());
    }
};



};
