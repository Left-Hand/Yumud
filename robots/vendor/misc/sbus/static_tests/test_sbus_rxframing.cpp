#include "../sbus.hpp"
#include <array>

using namespace ymd;
using namespace robots;


namespace{


struct Serializer{
    using Error = Infallible;

    std::array<uint8_t, 28> buffer;
    size_t ind = 0;

    constexpr Result<void, Error> push_byte(const uint8_t byte){
        return push_bytes(std::span(&byte, 1));
    }

    constexpr Result<void, Error> push_bytes(std::span<const uint8_t> input_bytes){
        for(size_t i = 0; i < input_bytes.size(); i++){
            buffer[ind + i] = input_bytes[i];
        }
        ind += input_bytes.size();
        return Ok();
    }

    constexpr size_t length() const noexcept {
        return ind;
    }

    constexpr std::span<const uint8_t> collected_bytes() const noexcept {
        return std::span<const uint8_t>(buffer.data(), ind);
    }
};

[[maybe_unused]] static void test_tx_framing(){
    static constexpr auto payload = std::to_array<uint8_t>({
        1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22
    });

    static constexpr auto flag_code = sbus::FlagCode{0xe0}; 

    static constexpr auto ser = [&]{
        Serializer s;
        // s.push_byte(1);
        sbus::serialize_sbus_frame(s, std::span(payload), flag_code).unwrap();
        return s;
    }();

    static_assert(ser.buffer[0] == sbus::HEADER_BYTE);
    static_assert(ser.buffer[1] == 1);
    static_assert(ser.buffer[23] == 0xe0);
    static_assert(ser.buffer[24] == 0);

    static_assert(ser.length() == 25);
}


[[maybe_unused]] static void test_rx_framing(){
    static constexpr auto payload = std::to_array<uint8_t>({
        1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22
    });

    static constexpr auto flag_code = sbus::FlagCode{0xe0}; 

    static constexpr auto ser = [&]{
        Serializer s;
        sbus::serialize_sbus_frame(s, std::span(payload), flag_code).unwrap();
        return s;
    }();

    constexpr auto state = [&] -> sbus::RxFramingState{
        sbus::RxFramingState s;
        s.reset();
        for(size_t i = 0; i < ser.length(); i++){
            s.push_byte(ser.buffer[i]);
        }
        return s;
    }();

    static_assert(state.is_frame_ready());
    static_assert(state.payload[0] == 1);
    static_assert(state.flag_code.bits == 0xe0);

}


}