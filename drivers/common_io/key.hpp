#pragma once

#include "dsp/filter/homebrew/debounce_filter.hpp"

namespace ymd::drivers{

struct Key final{

public:
    struct Config{
        hal::PinErased  gpio;
        BoolLevel act_level;
		uint8_t flip_threshold = 2;
		uint8_t pipe_length = 8;
    };

    explicit Key(
        const Config & cfg
    ):
        gpio_(cfg.gpio),  
        act_level_(cfg.act_level),
        filter_(typename dsp::DebounceFilter::Config{
            .flip_threshold = cfg.flip_threshold,
            .pipe_length = cfg.pipe_length,
        }){;}


    void update() {
        last_state = now_state;
        filter_.update(gpio_.read() == act_level_);
        now_state = filter_.is_active();
    }

    [[nodiscard]] bool just_pressed() const noexcept {
        return last_state == false and now_state == true;
    }

    [[nodiscard]] bool is_pressed() const noexcept {
        return now_state == true;
    }

    hal::PinErased  io(){
        return gpio_;
    }

private:
    hal::PinErased  gpio_;
    BoolLevel act_level_;
    dsp::DebounceFilter filter_;

    bool last_state = false;
    bool now_state = false;
};


}