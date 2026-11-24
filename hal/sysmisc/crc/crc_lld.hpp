#pragma once

#include <cstdint>

namespace ymd::lld{

void crc_reset();
void crc_push_u32(const uint32_t x);
uint32_t crc_get_result();
}