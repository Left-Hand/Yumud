#include "mc_prelude.hpp"
#include "mc_config.hpp"
#include "motor_dsp/dsp_fft32.hpp"

namespace ymd::remnfoc{


[[maybe_unused]] __no_inline 
static void process_sensorless_observer_calc(AllState & state, const FnSwitches fn_switches){


    // if(1){//sensorless observer
    if(false){//sensorless observer
        constexpr auto L = PHASE_INDUCTANCE_MH * uq32(0.001);
        constexpr auto R = PHASE_RESISTANCE_OHM;
        constexpr auto lambda = FLUX_LINKAGE;
        auto & flux_ob_state = state.flux_ob_state;

        const auto iaib = state.alphabeta_curr_raw;
        const auto vavb = state.alphabeta_volt_final;
        [[maybe_unused]] const auto prev_iaib = state.prev_alphabeta_curr_raw;


        const auto R_iaib = R * iaib;


        #if 0
        // MXLEMMING

        #if 0
        auto x1 = flux_ob_state.x1;
        auto x2 = flux_ob_state.x2;

        x1 += (vavb[0] - R_iaib[0]) * TSAMPLE - L * (iaib[0] - prev_iaib[0]);
        x2 += (vavb[1] - R_iaib[1]) * TSAMPLE - L * (iaib[1] - prev_iaib[1]);

        x1 = math::clamp2(x1, lambda);
        x2 = math::clamp2(x2, lambda);

        flux_ob_state.x1_slowlp = lpf_10hz(flux_ob_state.x1_slowlp, x1);
        flux_ob_state.x2_slowlp = lpf_10hz(flux_ob_state.x2_slowlp, x2);
        flux_ob_state.x1_slowhp = hpf_1o(flux_ob_state.x1_slowhp, x1, flux_ob_state.x1, ALPHA_10HZ);
        flux_ob_state.x2_slowhp = hpf_1o(flux_ob_state.x2_slowhp, x2, flux_ob_state.x2, ALPHA_10HZ);

        flux_ob_state.x1 = x1;
        flux_ob_state.x2 = x2;
        #else

        // 保存上一时刻的输入
        const auto x1_prev = flux_ob_state.x1;
        const auto x2_prev = flux_ob_state.x2;

        auto x1 = x1_prev;
        auto x2 = x2_prev;

        const auto x1_delta = (vavb[0] - R_iaib[0]) * TSAMPLE - L * (iaib[0] - prev_iaib[0]);
        const auto x2_delta = (vavb[1] - R_iaib[1]) * TSAMPLE - L * (iaib[1] - prev_iaib[1]);

        x1 = math::clamp2(x1 + x1_delta, lambda);
        x2 = math::clamp2(x2 + x2_delta, lambda);

        flux_ob_state.x1_slowlp = lpf_10hz(flux_ob_state.x1_slowlp, x1);
        flux_ob_state.x2_slowlp = lpf_10hz(flux_ob_state.x2_slowlp, x2);

        // 使用上一时刻的输入值
        // flux_ob_state.x1_slowhp = hpf_1o_delta(
        //     flux_ob_state.x1_slowhp,  // y_prev
        //     x1_delta,
        //     uq32::from_bits(~ALPHA_10HZ.to_bits())
        // );

        // flux_ob_state.x1_slowhp = leaky_1o(
        //     flux_ob_state.x1_slowhp, x1_delta *CONF_FOC_FREQ, uq32::from_bits(~ALPHA_10HZ.to_bits())
        // );

        // flux_ob_state.x1_slowhp = x1 - x1_prev;
        // flux_ob_state.x2_slowhp = hpf_1o(
        //     flux_ob_state.x2_slowhp,
        //     x2,
        //     x2_prev,                  // x[n-1] 上一时刻输入 ← 关键！
        //     ALPHA_10HZ
        // );

        flux_ob_state.x1 = x1;
        flux_ob_state.x2 = x2;
        #endif

        auto pll_input_sine = x2;
        auto pll_input_cosine = x1;

        if(math::abs(state.observer_pll_state.angluar_speed.to_turns()) > 30){
            pll_input_sine -= flux_ob_state.x2_slowlp;
            pll_input_cosine -= flux_ob_state.x1_slowlp;
        }
    
        OBSERVER_PLL_COEFFS.iterate(state.observer_pll_state, {
            iq16(pll_input_sine) * 80,
            iq16(pll_input_cosine) * 80
        });
        #else
        // ORTEGA
        
        const auto L_iaib = L * iaib;
        
        // https://zhuanlan.zhihu.com/p/887911569 反馈增益的设置是定为20000-100000之间调整
        [[maybe_unused]] constexpr auto gamma_half = 70000;
        constexpr auto gamma_half_dt = uq16(float(gamma_half) / CONF_FOC_FREQ);

        const auto lem1 = flux_ob_state.x1 - L_iaib[0];
        const auto lem2 = flux_ob_state.x2 - L_iaib[1];
        auto abs_lem = math::square(lem1) + math::square(lem2);
        // auto abs_lem = math::mag(lem1, lem2);
        auto err = (lambda - abs_lem);

        if (err > 0) {
            err = 0;
        }

        auto x1_delta = (vavb[0] - R_iaib[0]) * TSAMPLE + (lem1) * err * gamma_half_dt;
        auto x2_delta = (vavb[1] - R_iaib[1]) * TSAMPLE + (lem2) * err * gamma_half_dt;

        auto x1 = flux_ob_state.x1;
        auto x2 = flux_ob_state.x2;
        
        x1 += x1_delta;
        x2 += x2_delta;

        flux_ob_state.x1_slowlp = lpf_10hz(flux_ob_state.x1_slowlp, lem1);
        flux_ob_state.x2_slowlp = lpf_10hz(flux_ob_state.x2_slowlp, lem2);

        flux_ob_state.x1 = x1;
        flux_ob_state.x2 = x2;

        flux_ob_state.lem1 = lem1;
        flux_ob_state.lem2 = lem2;

        flux_ob_state.flux_err = err;
        flux_ob_state.abs_lem = abs_lem;

        auto pll_input_sine = x2 - L_iaib[1];
        auto pll_input_cosine = x1 - L_iaib[0];

        if(math::abs(state.observer_pll_state.angluar_speed.to_turns()) > 30){
            pll_input_sine -= flux_ob_state.x2_slowlp;
            pll_input_cosine -= flux_ob_state.x1_slowlp;
        }
    
        OBSERVER_PLL_COEFFS.iterate(state.observer_pll_state, {
            iq16(pll_input_sine) * 80, 
            iq16(pll_input_cosine) * 80
        });
        // OBSERVER_PLL_COEFFS.iterate(state.observer_pll_state, {
        //     iq16(40 * (flux_ob_state.x2 - lem2)),
        //     iq16(40 * (flux_ob_state.x1 - lem1))
        // });

        #endif

        state.observer_elec_angle = make_angular_from_turns(
            state.observer_pll_state.angle.to_turns()
        );
    }
}

[[maybe_unused]] __no_inline 
static void process_cogging_harmonic_anti(AllState & state, const FnSwitches fn_switches){
    #if 0
    {
        //anti cogging encoder harmonic, n = POLE_PAIRS * 6

        // y_hat = hat_theta + hat_b1 * np.sin(n * hat_theta) + hat_b2 * np.cos(n * hat_theta)
        // e = theta_meas - y_hat
        // hat_theta += (z2_f + l1 * e) * dt
        // l2dt = l2 * dt
        // hat_b1 += e * (np.sin(n * hat_theta)) * l2dt
        // hat_b2 += e * (np.cos(n * hat_theta)) * l2dt

        static constexpr size_t POLE_PAIRS = POLE_PAIRS * 2;
        // static constexpr size_t POLE_PAIRS_6X = POLE_PAIRS * 6;
        static constexpr size_t POLE_PAIRS_6X = POLE_PAIRS;
        // [[maybe_unused]] static constexpr iq32 MAX_B = iq32((1.0 / TAU / POLE_PAIRS_6X));
        // [[maybe_unused]] static constexpr iq32 MAX_B = iq32((1.0 / TAU / POLE_PAIRS_6X));
        [[maybe_unused]] static constexpr iq32 MAX_B = iq32((1.0 / POLE_PAIRS_6X));
        [[maybe_unused]] constexpr float MAX_B_f = float(MAX_B);
        // [[maybe_unused]] static constexpr iq20 MAX_B = iq20((1.0 / TAU / POLE_PAIRS) * 0.8);
        // [[maybe_unused]] static constexpr iq32 MAX_B = iq32(1.0);

        auto & peac_state = state.peac_state;

        #if 0
        static constexpr size_t L1 = 115;
        static constexpr size_t L2 = 8;
        #else
        [[maybe_unused]] static constexpr size_t L1 = 115;
        // static constexpr size_t L2 = 2;
        static constexpr auto ALPHA = uq32(0.0001);
        #endif

        // static constexpr uq32 L1DT = uq32(float(L1) / CONF_FOC_FREQ);


        const uq32 harm_turns = uq32::from_bits(peac_state.hat_turns.to_bits() & UINT32_MAX) 
            * (POLE_PAIRS_6X); 

        std::tie(peac_state.harm_s, peac_state.harm_c) = math::sincospu(harm_turns);

        #if 0
        const iq32 harm = iq32::from_bits(
            + intrinsics::mul32hss(peac_state.hat_b1.to_bits(), harm_s.to_bits())
            + intrinsics::mul32hss(peac_state.hat_b2.to_bits(), harm_c.to_bits())
        ) << 1;
        #else
        const iq20 harm = peac_state.hat_b1 * peac_state.harm_s + peac_state.hat_b2 * peac_state.harm_c;
        // const iq32 harm = peac_state.hat_b2 * peac_state.harm_s;
        #endif

        iq20 e = iq20(math::fixed_downcast<20>(state.encoder_abs_position64) - math::fixed_downcast<20>(peac_state.hat_turns))
            - iq20(harm)
            ;

        peac_state.debug.e = e;
        peac_state.harm = harm;
        peac_state.debug.harm_turns = harm_turns;

        // const iq32 e_l1dt = l1dt * e;
        // const iq32 e_l2dt = l2dt * e;

        [[maybe_unused]] const auto now_x2 = state.relinit_ltd_state.x2;

        // peac_state.hat_turns = peac_state.hat_turns + iiq32::from_bits((math::clamp2(now_x2 + e * L1, 200_iq20) * TSAMPLE).to_bits() << 12);
        // peac_state.hat_turns = peac_state.hat_turns + iiq32::from_bits((math::clamp2(now_x2 + e * L1, 200_iq20) * TSAMPLE).to_bits() << 12);
        peac_state.hat_turns = peac_state.hat_turns + iiq32::from_bits((peac_state.hat_speed * TSAMPLE).to_bits() << 12);
        // peac_state.hat_speed = peac_state.hat_speed + (math::clamp2(e * L1, 200_iq20)) * TSAMPLE;
        peac_state.hat_speed = peac_state.hat_speed + math::roundlsb_downcast<20>(
                extended_mul(iq20(2 * (-peac_state.hat_speed)), HIGHCUTOFF_ENCODER_LTD2O.r_dt) 
                + extended_mul(iq20(e), HIGHCUTOFF_ENCODER_LTD2O.r2_dt));

        // static constexpr uq32 ALPHA = calc_lpf;
        // peac_state.hat_b1 += math::mul_roundlsb(e, harm_s * ALPHA);
        peac_state.hat_b1 += math::mul_roundlsb(iq32(peac_state.harm_s * ALPHA), 1000 * e);
        peac_state.hat_b2 += math::mul_roundlsb(iq32(peac_state.harm_c * ALPHA), 1000 * e);
        // peac_state.hat_b1 += math::mul_roundlsb(e, harm_s);
        // peac_state.hat_b2 += math::mul_roundlsb(e, harm_c);

        peac_state.hat_b1 = math::clamp2(peac_state.hat_b1, MAX_B);
        peac_state.hat_b2 = math::clamp2(peac_state.hat_b2, MAX_B);

    }
    
            if(fn_switches.encoder_harmonic_suppression_en){
                encoder_abs_position64 += iiq32::from_bits(state.peac_state.harm.to_bits());
            }
    #endif

}





#if 0
[[maybe_unused]] __no_inline 
static void process_position_proc(AllState & state, const FnSwitches fn_switches){


    {
        
        auto iterate_openloop_angle = [&]{


            state.openloop_elec_speed = 5.80_iq16;

            state.openloop_elec_angle = make_angular_from_turns(
                state.openloop_elec_angle.to_turns() 
                + uq32(TSAMPLE * state.openloop_elec_speed)
            );
        };



        std::tie(state.elec_angle, state.elec_speed) = [&] -> std::tuple<Angular<uq32>, iq20>{
            switch(fn_switches.elec_angle_source){
                case ElecAngleSource::Openloop:{
                    iterate_openloop_angle();
                    const auto elec_angle = state.openloop_elec_angle;
                    const auto elec_speed = state.openloop_elec_speed;
                    return {elec_angle, elec_speed};
                }

                case ElecAngleSource::Observer:{
                    const auto elec_angle = state.observer_elec_angle;

                    //use integral instead
                    const auto elec_speed = (iq20)state.observer_pll_state.angluar_speed_integral.to_turns();
                    return {elec_angle, elec_speed};
                }
                
                
                case ElecAngleSource::Hfi:{
                    const auto elec_angle = state.hfi_elec_angle;
                    const auto elec_speed = iq20(0);
                    return {elec_angle, elec_speed};
                }
                
                case ElecAngleSource::MagEncoder:
                case ElecAngleSource::AbzEncoder:
                

            }
            __builtin_unreachable();
        }();

    }
};

#endif



#if 0

[[maybe_unused]] __no_inline static 
void process_harmonic_suppression(
    AllState & state, 
    const FnSwitches fn_switches,
    iq16 elec_speed
){
    // if(fn_switches.current_harmonic_suppression_en){
    // if(true){
    if(false){
        // Analysis and Control of Current Harmonic in IPMSMField-Oriented Control System
        // DOI：10.1109/TPEL.2022.3155243

        bool is_traditional = true;
        const auto dq_curr_ref = state.dq_curr_ref;


        const auto elec_sincos_5x = math::Rotation2<iq31>::from_angle(elec_angle * 5u);

        #if 0
        const auto elec_sincos_6x = elec_sincos_5x.rotate(elec_sincos);
        const auto elec_sincos_7x = elec_sincos_6x.rotate(elec_sincos);
        #else

        const auto elec_sincos_6x = math::Rotation2<iq31>::from_angle(elec_angle * 6u);
        const auto elec_sincos_7x = math::Rotation2<iq31>::from_angle(elec_angle * 7u);
        #endif

        const auto alphabeta_curr_harmonic = (state.alphabeta_curr_raw - state.alphabeta_curr_ref);

        const auto dq5_curr_raw = alphabeta_curr_harmonic.inv_rotate(elec_sincos_5x);
        const auto dq7_curr_raw = alphabeta_curr_harmonic.inv_rotate(elec_sincos_7x);

        state.dq5_curr_raw = dq5_curr_raw;
        state.dq7_curr_raw = dq7_curr_raw;

        // const auto lpf_alpha = ALPHA_1HZ;
        const auto lpf_alpha = ALPHA_01HZ;

        state.dq5_curr_lp[0] = lpf_1o(state.dq5_curr_lp[0], dq5_curr_raw[0], lpf_alpha);
        state.dq5_curr_lp[1] = lpf_1o(state.dq5_curr_lp[1], dq5_curr_raw[1], lpf_alpha);

        state.dq7_curr_lp[0] = lpf_1o(state.dq7_curr_lp[0], dq7_curr_raw[0], lpf_alpha);
        state.dq7_curr_lp[1] = lpf_1o(state.dq7_curr_lp[1], dq7_curr_raw[1], lpf_alpha);

        const auto is5c = state.dq5_curr_lp.q;
        const auto is5s = state.dq5_curr_lp.d;

        const auto is7c = state.dq7_curr_lp.q;
        const auto is7s = state.dq7_curr_lp.d;

        const auto pi_weak_factor = uq32(0.992);
        // const auto pi_weak_factor = uq32(0.099);


        const iq20 kp = PI_CONTROLLER_COEFFS.kp * pi_weak_factor;
        // const iq20 kp = 0;
        const iq20 ki_discrete = PI_CONTROLLER_COEFFS.ki_discrete * pi_weak_factor;
        
        auto & harmonic_state = state.harmonic_state;

        if(is_traditional){
            auto & vs5c_integral = harmonic_state.integrals[0];
            auto & vs5s_integral = harmonic_state.integrals[1];
            auto & vs7c_integral = harmonic_state.integrals[2];
            auto & vs7s_integral = harmonic_state.integrals[3];

            #define RUN_PI_CONTROLLER(v, i)\
            const iq20 i##_err = (0-i);\
            v##_integral = math::clamp2(v##_integral + i##_err * ki_discrete, iq20(0.7));\
            [[maybe_unused]] auto v = v##_integral + kp * i##_err;\

            RUN_PI_CONTROLLER(vs5c, is5c)
            RUN_PI_CONTROLLER(vs5s, is5s)
            RUN_PI_CONTROLLER(vs7c, is7c)
            RUN_PI_CONTROLLER(vs7s, is7s)

            [[maybe_unused]] const auto c_6 = elec_sincos_6x.cosine();
            [[maybe_unused]] const auto c_n6 = c_6;
            [[maybe_unused]] const auto s_6 = elec_sincos_6x.sine();
            [[maybe_unused]] const auto s_n6 = -s_6;

            //Fig 5
            const auto delta_vd6_in = 
                // vs5c * c_n6 - vs5s * s_n6 
                + vs7c * c_6 - vs7s * s_6
            ;
            const auto delta_vq6_in = 
                // vs5c * s_n6 + vs5s * c_n6 
                + vs7c * s_6 + vs7s * c_6
            ;

            harmonic_state.delta_vd6_in = delta_vd6_in;
            harmonic_state.delta_vq6_in = delta_vq6_in;

            #undef RUN_PI_CONTROLLER
        }else{
            // [25]
            const auto id6c = is7c + is5c;
            const auto id6s = is7s + is5s;

            // [26]
            const auto iq6c = is7c - is5c;
            const auto iq6s = is7s - is5s;

            harmonic_state.id6c = id6c;
            harmonic_state.id6s = id6s;
            harmonic_state.iq6c = iq6c;
            harmonic_state.iq6s = iq6s;

            const auto phi_td = uq32((12 * elec_speed) * TSAMPLE);
            // const auto phi_td = uq32(0);

            const auto [phi_s, phi_c] = math::sincospu(phi_td);

            auto & vd6c_integral = harmonic_state.integrals[0];
            auto & vd6s_integral = harmonic_state.integrals[1];
            auto & vq6c_integral = harmonic_state.integrals[2];
            auto & vq6s_integral = harmonic_state.integrals[3];

            #define RUN_PI_CONTROLLER(v, i)\
            const iq20 i##_err = (0-i);\
            v##_integral = math::clamp2(v##_integral + i##_err * ki_discrete, iq20(0.4));\
            auto v = v##_integral + kp * i##_err;\

            RUN_PI_CONTROLLER(vd6c, id6c)
            RUN_PI_CONTROLLER(vd6s, id6s)
            RUN_PI_CONTROLLER(vq6c, iq6c)
            RUN_PI_CONTROLLER(vq6s, iq6s)

            constexpr auto L = PHASE_INDUCTANCE_MH * uq32(0.001);
            // constexpr auto R = PHASE_RESISTANCE_OHM;
            const auto dec_factor = kp * phi_s - 6 * elec_omega_rads * L;

            vd6c += id6s * dec_factor;
            vd6s -= id6c * dec_factor;
            vq6c += iq6s * dec_factor;
            vq6s -= iq6c * dec_factor;

            #undef RUN_PI_CONTROLLER

            // [36]
            const auto vd6c_in = vd6c * phi_c - vd6s * phi_s;
            const auto vd6s_in = vd6s * phi_c + vd6c * phi_s;

            // [37]
            const auto vq6c_in = vq6c * phi_c - vq6s * phi_s;
            const auto vq6s_in = vq6s * phi_c + vq6c * phi_s;

            // const auto [s6, c6] = elec_sincos_6x;
            const auto s6 = elec_sincos_6x.sine();
            const auto c6 = elec_sincos_6x.cosine();

            // [38]
            const auto delta_vd6_in = vd6c_in * c6 - vd6s_in * s6;
            const auto delta_vq6_in = vq6c_in * s6 + vq6s_in * c6;

            harmonic_state.delta_vd6_in = delta_vd6_in;
            harmonic_state.delta_vq6_in = delta_vq6_in;
        }

    }
}

#endif


[[maybe_unused]] __no_inline static 
void process_hfi_generate(
    AllState & state, 
    const FnSwitches fn_switches
){
    auto & hfi_state = state.hfi_state;


    // const bool hfi_enabled = true;
    const auto hfi_method = fn_switches.hfi_method;
    const bool hfi_enabled = hfi_method != HfiMethod::Disabled;
    const bool hfi_use_spin = hfi_method == HfiMethod::Spin;

    if(hfi_enabled){
        auto & table = SINCOS_32STEP_TABLE;
        static constexpr size_t TABLE_SIZE = std::tuple_size_v<std::decay_t<decltype(table)>>;
        static_assert(std::has_single_bit(TABLE_SIZE));

        const auto table_idx_mask = TABLE_SIZE - 1;
        const auto hfi_modu_depth = CONF_HFI_MODU_DEPTH_LIMIT;


        auto calc_spin_hfi_dutycycle = [&] -> AlphaBetaCoord<iq20>{
            const auto lg2_len_hfi_samples = 5;
            const auto len_hfi_samples = 1 << lg2_len_hfi_samples;

            const auto table_fact = TABLE_SIZE / len_hfi_samples;
            
            const auto now_hfi_idx = hfi_state.hfi_idx;
            if(now_hfi_idx >= len_hfi_samples) __builtin_unreachable();
            const auto [s_bin1,c_bin1] = table[(now_hfi_idx * table_fact) & table_idx_mask];
            const auto [s_bin2,c_bin2] = table[(now_hfi_idx * table_fact * 2) & table_idx_mask];

            const auto hfi_response = dot2v2(
                state.alphabeta_curr_raw.alpha, c_bin1,
                state.alphabeta_curr_raw.beta, s_bin1
            );

            if(hfi_state.hfi_is_neg_samp){
                const auto di = hfi_response - hfi_state.hfi_response;
                hfi_state.hfi_response = hfi_response;

                auto next_hfi_idx = now_hfi_idx + 1;


                if(next_hfi_idx >= len_hfi_samples){
                    next_hfi_idx = 0;

                    hfi_state.spinhfi_bin0_real_response = hfi_state.spinhfi_bin0_real_response_acc >> lg2_len_hfi_samples;
                    hfi_state.spinhfi_bin0_real_response_acc = 0;

                    hfi_state.spinhfi_bin2_real_response = hfi_state.spinhfi_bin2_real_response_acc >> lg2_len_hfi_samples;
                    hfi_state.spinhfi_bin2_real_response_acc = 0;

                    hfi_state.spinhfi_bin2_imag_response = hfi_state.spinhfi_bin2_imag_response_acc >> lg2_len_hfi_samples;
                    hfi_state.spinhfi_bin2_imag_response_acc = 0;

                    hfi_state.spinhfi_bin2_real_response_slowlp = lpf_100hz(hfi_state.spinhfi_bin2_real_response_slowlp, hfi_state.spinhfi_bin2_real_response);
                    hfi_state.spinhfi_bin2_imag_response_slowlp = lpf_100hz(hfi_state.spinhfi_bin2_imag_response_slowlp, hfi_state.spinhfi_bin2_imag_response);
                }else{
                    hfi_state.spinhfi_bin0_real_response_acc += di;

                    hfi_state.spinhfi_bin2_real_response_acc += di * c_bin2;
                    hfi_state.spinhfi_bin2_imag_response_acc += di * s_bin2;
                }


                hfi_state.hfi_idx = next_hfi_idx;
            }else{
                hfi_state.hfi_response = hfi_response;
            }


            auto bin2_real_response = hfi_state.spinhfi_bin2_real_response;
            auto bin2_imag_response = hfi_state.spinhfi_bin2_imag_response;

            if(math::abs(state.hfi_pll_state.angluar_speed_integral.to_turns()) > 10){
                bin2_real_response -= hfi_state.spinhfi_bin2_real_response_slowlp;
                bin2_imag_response -= hfi_state.spinhfi_bin2_imag_response_slowlp;
            }

            HFI_PLL_COEFFS.iterate(state.hfi_pll_state, {
                iq16((bin2_imag_response) * 35),
                iq16((bin2_real_response) * 35)
            });

            // HFI_PLL_COEFFS.iterate_err(state.hfi_pll_state,
            //     iq16(iq32(math::atan2pu(bin2_imag_response, bin2_real_response)) - iq32(state.hfi_pll_state.angle.to_turns()))
            // );

            const auto now_hfi_lap_angle2x = state.hfi_pll_state.angle.cast_inner<uq16>();

            const auto hfi_diff_angle2x = (now_hfi_lap_angle2x.cast_inner<iq16>()
                - hfi_state.prev_hfi_lap_angle2x.cast_inner<iq16>()).signed_normalized();

            hfi_state.prev_hfi_lap_angle2x = now_hfi_lap_angle2x;
            hfi_state.hfi_multilap_angle2x = hfi_state.hfi_multilap_angle2x + hfi_diff_angle2x;

            auto hfi_elec_angle = make_angular_from_turns(uq32(math::frac(hfi_state.hfi_multilap_angle2x.to_turns() >> 1)));
            state.hfi_elec_angle = hfi_elec_angle;

            if(hfi_state.hfi_is_neg_samp){
                hfi_state.hfi_is_neg_samp = false;
                return AlphaBetaCoord<iq20>{
                    .alpha = hfi_modu_depth * c_bin1,
                    .beta = hfi_modu_depth * s_bin1,
                };
            }else{
                hfi_state.hfi_is_neg_samp = true;
                return AlphaBetaCoord<iq20>{
                    .alpha = (-hfi_modu_depth) * c_bin1,
                    .beta = (-hfi_modu_depth) * s_bin1,
                };
            }
        };




        auto calc_pulse_hfi_dutycycle = [&] -> AlphaBetaCoord<iq20>{
            const auto lg2_len_hfi_samples = 5;
            const auto len_hfi_samples = 1 << lg2_len_hfi_samples;

            const auto table_fact = TABLE_SIZE / len_hfi_samples;

            // const Angular<uq32> est_angle = state.hfi_pll_state.angle;
            #if 0
            const Angular<uq32> est_angle = Zero;
            const auto est_angle_sincos = math::Rotation2<iq31>::from_angle(est_angle);
            #else
            const Angular<uq32> est_angle = state.hfi_pll_state.angle;
            const auto est_angle_sincos = math::Rotation2<iq31>::from_angle(est_angle);

            #endif


            const auto now_hfi_idx = hfi_state.hfi_idx;
            if(now_hfi_idx >= len_hfi_samples) __builtin_unreachable();
            const auto [s_bin1,c_bin1] = table[(now_hfi_idx * table_fact) & table_idx_mask];

            const auto est_dq_curr = state.alphabeta_curr_raw.inv_rotate(est_angle_sincos);

            // if(hfi_state.hfi_is_neg_samp){
                // const auto di = hfi_response - hfi_state.hfi_response;
                // hfi_state.hfi_response = hfi_response;

                auto next_hfi_idx = now_hfi_idx + 1;
                if(next_hfi_idx >= len_hfi_samples){
                    next_hfi_idx = 0;
                }else{

                }

                // hfi_state.pulsehfi_q_response = di * c_bin1;
                hfi_state.pulsehfi_q_response = lpf_500hz(hfi_state.pulsehfi_q_response, est_dq_curr.q * c_bin1);
                // hfi_state.pulsehfi_q_response = est_dq_curr.q / est_dq_curr.d;
                // hfi_state.pulsehfi_q_response = est_dq_curr.d;


                hfi_state.hfi_idx = next_hfi_idx;

            // }else{
            //     hfi_state.hfi_response = hfi_response;
            // }


            HFI_PLL_COEFFS.iterate_err(state.hfi_pll_state, hfi_state.pulsehfi_q_response * 0.9_iq16);
            auto hfi_elec_angle = state.hfi_pll_state.angle;
            state.hfi_elec_angle = hfi_elec_angle + make_angular_from_turns(0.5_uq32);


            const auto dq_dutycycle = DqCoord<iq20>{
                // hfi_modu_depth * (hfi_state.hfi_is_neg_samp ? c_bin1 : -c_bin1),
                hfi_modu_depth * (c_bin1),
                0.0_iq20
            };

            hfi_state.hfi_is_neg_samp = !hfi_state.hfi_is_neg_samp;

            return (dq_dutycycle).rotate(est_angle_sincos);

        };


        state.alphabeta_dutycycle_hfi = [&] -> AlphaBetaCoord<iq20> {
            if(hfi_use_spin){
                return calc_spin_hfi_dutycycle();
            }else{
                return calc_pulse_hfi_dutycycle();
            }
            __builtin_unreachable();
        }();

        state.alphabeta_dutycycle_final += state.alphabeta_dutycycle_hfi;
    }

}

}