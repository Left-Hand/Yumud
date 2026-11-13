#pragma once

#include "stl06n_primitive.hpp"
#include "stl06n_msgs.hpp"


namespace ymd::drivers::stl06n{




class [[nodiscard]] RxFramingState final{
public:
    using Self = RxFramingState;


    alignas(4) std::array<uint8_t, 48> buffer;


    struct CommandCode{
        uint8_t bits;

        constexpr Option<Command> parse() const noexcept {
            return Command::try_from_u8(bits);
        }
    };

    Option<Command> may_command = None;

    enum class FsmState:uint8_t{
        AwaitingHeader = 0,
        AwaitingVerlen,
        Payload,
    };


    FsmState fsm_state = FsmState::AwaitingHeader;


    size_t buffer_length;


    constexpr void push_byte(const uint8_t byte){

        auto set_fsm_state = [this](const FsmState new_state){ fsm_state = new_state; };

        switch(fsm_state){
            case FsmState::AwaitingHeader:
                if(byte != HEADER_TOKEN){
                    reset();
                    return;
                }
                set_fsm_state(FsmState::AwaitingVerlen);
                return;

            case FsmState::AwaitingVerlen:
                may_command = Command::try_from_u8(byte);

                if(may_command.is_none()){
                    reset();
                    return;
                }

                set_fsm_state(FsmState::Payload);

                return;

            case FsmState::Payload:
                if(buffer_length >= buffer.size()) PANIC();
                buffer[buffer_length] = byte;
                buffer_length++;
                return;

        }

        __builtin_unreachable();
    }

    constexpr void push_bytes(const std::span<const uint8_t> bytes){
        for(const auto byte: bytes){
            push_byte(byte);
        }
    }



    constexpr void reset(){
        std::fill(buffer.begin(), buffer.end(), 0);
        buffer_length = 0;
        fsm_state = FsmState::AwaitingHeader;
        may_command = None;
    }


    static constexpr Self from_default(){
        Self self;
        self.reset();
        return self;
    }

    constexpr bool has_event() const {
        if(fsm_state != FsmState::Payload) return false;
        const auto command = may_command.unwrap();
        return (buffer_length > command.payload_length());
    }

    constexpr Event get_event_then_reset(){
        auto guard = make_scope_guard([&]{
            reset();
        });

        const auto command = may_command.unwrap();
        const size_t num_context_bytes = command.payload_length();

        const std::span<const uint8_t> context_bytes = std::span(buffer.data(), num_context_bytes);

        //尾元素本身指向crc8校验 并不构成越界
        const uint8_t actual_crc = buffer.data()[num_context_bytes];
        const uint8_t expected_crc = Crc8Builder()
            .push_byte(HEADER_TOKEN)
            .push_byte(command.to_u8())
            .push_bytes(context_bytes)
            .finalize();


        if(expected_crc != actual_crc) [[unlikely]]{
            const auto event = Event(Event::InvalidCrc{
                .command = command,
                .expected = expected_crc,
                .actual = actual_crc
            });
            return (Event(event));
        }

        switch(command.kind()){
            case Command::Sector:{
                const auto & sector = *reinterpret_cast<const LidarSectorPacket *>(context_bytes.data());
                const auto event = Event(Event::DataReady{.sector = sector});
                return (Event(event));
            }
            case Command::Start:
                return (Event(Event::Start{}));
            case Command::Stop:
                return (Event(Event::Stop{}));
            case Command::SetSpeed:
                return (Event(Event::SetSpeed{}));
            case Command::GetSpeed:{
                //context_bytes[0] 为数据长度字段 固定为4
                const auto speed = LidarSpinSpeedCode::from_bytes(
                    context_bytes[1], context_bytes[2]
                );
                return (Event(Event::GetSpeed{.speed = speed}));
            }
        }
        __builtin_unreachable();
    }




};

}
