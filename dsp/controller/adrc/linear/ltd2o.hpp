#pragma once

#include "dsp/controller/adrc/prelude.hpp"
// #include "core/math/mul.hpp"
#include "core/math/fixed/fixed.hpp"
#include "core/math/fixed/fxmath.hpp"

namespace ymd::dsp::adrc{



//基于高志强改编的二阶线性微分跟踪器 假定加速度是慢时变信号
template<>
struct [[nodiscard]] LinearTrackingDifferentiator<iq16, 2>{
public:
    // https://zhuanlan.zhihu.com/p/510927934
    // 线性跟踪微分器是双极点滤波器在阻尼比等于1时的一种特例
    // 线性跟踪微分器更关注输入信号的处理，所以要保证滤波器的阶跃响应没有超调。
    // 但这也导致线性跟踪微分器相位滞后非常严重，不太适合用在反馈滤波环节上。

    // 线性跟踪微分器不适合用在反馈滤波上，指令滤波效果又比不上那些带零点的滤波器

    // 通过简单的整定，我们可以把中低频的模型问题和高频的未建模动态一并处理掉，
    // 一个系统总有一些高频的未建模动态，所以“加个线性跟踪微分器处理处理”总是一个不错的选择

    // 在实际使用中 当用于反馈时一般给线性跟踪微分器几百hz的截止频率

    // 1/(r^2 + fc^2) = 1/(r ^ 2) / sqrt(2)
    // =>  fc = r * sqrt(sqrt(2) - 1)
    // =>  fc = r * 0.6435

    // 阶越时域表达式
    // \left(1-e^{-rx}-rxe^{-rx}\right)
    // \ g'\left(x\right)=r^{2}xe^{-rx}

    // 对于单位阶跃信号 一阶导最大绝对值为r/e

    using delta_type = uq16;


    //采样间隔时间
    uq32 dt;

    //2 / r
    uq32 two_inv_r;
    
    // r / fs
    uq32 r_dt;

    // r^2 / fs
    uq16 r2_dt;


    struct [[nodiscard]] Config{
        // 采样频率
        uint32_t fs;

        // 快速因子r 通过r的频率的信号响应减半
        uint32_t r;
    };

    using Self = LinearTrackingDifferentiator;
    static constexpr Result<Self, StringView> try_from(const Config & cfg) noexcept {

        if(cfg.fs >= 65536) [[unlikely]]
            return Err(StringView("fs >= 65536"));
        if(cfg.r >= 65536) [[unlikely]]
            return Err(StringView("r >= 65536"));
        if(cfg.r >= cfg.fs) [[unlikely]]
            return Err(StringView("r >= fs"));
        if(cfg.r < 4) [[unlikely]]
            return Err(StringView("r < 4"));

        #if 0
        const auto dt = uq32::from_bits(fxmath::details::div32u<32>(1, cfg.fs));
        const auto two_inv_r = uq32::from_bits(fxmath::details::div32u<32>(2, cfg.r));
        const auto r_dt = dt * cfg.r;
        const auto r2_dt = uq16::from_bits(uint32_t(uint64_t(cfg.r) * cfg.r * dt.to_bits()) >> 16);
        #else

        const auto dt = std::numeric_limits<uq32>::max() / cfg.fs;
        const auto two_inv_r = (std::numeric_limits<uq32>::max() / cfg.r) << 1;
        const auto r_dt = uq32::from_bits(static_cast<uint32_t>(
            uint64_t(cfg.r) * uint64_t(uint64_t(1) << 32) / cfg.fs));
        const auto r2_dt = uq16::from_bits(static_cast<uint32_t>(
            uint64_t(cfg.r)  * uint64_t(cfg.r) * uint64_t(uint64_t(1) << 16) / cfg.fs));
        #endif

        return Ok(Self{
            .dt =       dt,
            .two_inv_r =     two_inv_r,
            .r_dt =     r_dt,
            .r2_dt =        r2_dt
        });
    }

    // using State = SecondOrderState<iq16>;
    // constexpr void iterate(
    //     State & state, 
    //     const std::array<iq16, 2> ref
    // ) const noexcept {

    //     auto & x1_now = state.x1;
    //     auto & x2_now = state.x2;

    //     // 临界二阶阻尼系统
        
    //     // G(s) = 1 / (s ^ 2 + 2 * r * s + r ^ 2)
    //     // const auto x1_now_q16 = math::fixed_downcast<16>(x1_now);
    //     const auto x1_now_q16 = math::roundlsb_downcast<16>(x1_now);

    //     [[maybe_unused]] const iq16 e1 = ref[0] - x1_now_q16;
    //     [[maybe_unused]] const iq16 e2 = ref[1] - x2_now;

    //     x1_now = x1_now + static_cast<iiq32>(extended_mul(x2_now, dt));
    //     x2_now = x2_now + math::roundlsb_downcast<16>(
    //         extended_mul(iq16(2 * e2), r_dt) 
    //         + extended_mul(iq16(e1), r2_dt));
    // }

    // friend OutputStream & operator<<(OutputStream & os, const Self & self){
    //     return os << os.field("dt")(self.dt) << os.splitter() 
    //         << os.field("two_inv_r")(self.two_inv_r) << os.splitter()
    //         << os.field("r_dt")(self.r_dt) << os.splitter()
    //         << os.field("r2_dt")(self.r2_dt);
    // }

};


}