
#pragma once


#include <cstdint>

namespace ymd::robots::moteus{


/// Computes a moteus CAN arbitration ID from routing fields.
///
/// The moteus CAN protocol encodes routing information in the arbitration ID:
/// - bits 28:16 = can_prefix (13 bits)
/// - bit 15     = reply expected flag
/// - bits 14:8  = source (7 bits)
/// - bits 7:0   = destination (8 bits)
}