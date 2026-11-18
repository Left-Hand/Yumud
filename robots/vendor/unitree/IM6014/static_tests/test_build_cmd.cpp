#include "../im6014_msgs.hpp"


using namespace ymd;
using namespace robots::unitree::im6014;

namespace{

[[maybe_unused]] static void test_build_cmd_packet(){
    {
        static constexpr auto buffer = []{
            alignas(4) std::array<uint8_t, 20> temp_buffer;
            build_cmd_packet(temp_buffer)
                .add_header()
                .add_identifier(Identifier{
                    .id = 0xe, .status = 2, .timeout = 1
                })
                .add_tau_code(CodeFactory::make_tau_code_from_nm(1.0f))
                .add_x2_code(CodeFactory::make_x2code_from_speed(Angular<float>::from_radians(1)))
                .add_x1_code(CodeFactory::make_x1code_from_turns(5.0))
                .add_kp_code(CodeFactory::make_kpcode(3.0f))
                .add_kd_code(CodeFactory::make_kdcode(2.0f))
                .finalize();
            ;

            return temp_buffer;
        }();

        static_assert(buffer[0] == 0xee);
        static_assert(buffer[1] == 0xfe);
        static_assert(buffer[2] == 0xae);
        static_assert(buffer[3] == 0x00);
        static_assert(buffer[19] == 5);
    }


}

}