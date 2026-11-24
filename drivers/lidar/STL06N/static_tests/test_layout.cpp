#include "../stl06n_primitive.hpp"

using namespace ymd::drivers::stl06n;


static_assert(__builtin_offsetof(LidarSectorPacket, LidarSectorPacket::spin_speed_code) == 0);
static_assert(__builtin_offsetof(LidarSectorPacket, LidarSectorPacket::start_angle_code) == 2);
static_assert(__builtin_offsetof(LidarSectorPacket, LidarSectorPacket::packed_points) == 4);
static_assert(__builtin_offsetof(LidarSectorPacket, LidarSectorPacket::stop_angle_code) == 40);
static_assert(__builtin_offsetof(LidarSectorPacket, LidarSectorPacket::timestamp) == 42);

