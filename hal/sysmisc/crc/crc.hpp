#pragma once

#include "core/platform.hpp"
#include "crc_lld.hpp"
#include <span>

namespace ymd::hal{
struct [[nodiscard]] CrcBuilder final{

    static CrcBuilder from(){
        lld::crc_reset();
        return {};
    }

    static CrcBuilder push_u32(uint32_t x){
        lld::crc_push_u32(x);
        return {};
    }

    static CrcBuilder push_u32slice(std::span<const uint32_t> slice){
        const size_t len = slice.size();

        for(size_t index = 0; index < len; index++){
            lld::crc_push_u32(slice[index]);
        }

        return {};
    }

    [[nodiscard]] static uint32_t finish() {
        return lld::crc_get_result();
    }
};

}