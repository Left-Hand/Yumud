#include "../moteus_multiplex.hpp"

using namespace ymd::robots::moteus;


namespace{


[[maybe_unused]] static void test_subframe_type(){
    {
        static constexpr auto ft = SubframeType::from_u8_unchecked(0x28);
        static_assert(ft.category() == SubframeCategory::Reply);
    }

    {
        static constexpr auto ft = SubframeType::from_u8_unchecked(0x30);
        static_assert(ft.category() == SubframeCategory::Error);
        static constexpr auto al = ft.alternate_as<subframe_alternate::Error>();
        static_assert(al.is_read == false);
    }

    {
        static constexpr auto ft = SubframeType::from_u8_unchecked(0x01);
        static_assert(ft.category() == SubframeCategory::Write);
        static constexpr auto al = ft.alternate_as<subframe_alternate::Register>();
        static_assert(al.inline_quantity == 1);
        static_assert(al.resolution() == RESOLUTION_INT8);
    }
}



[[maybe_unused]] static void test_write_varuint(){
    using Storage =  std::array<uint8_t, 5>;
    struct Procedure{
        Storage buf;
        size_t len;

        static constexpr Procedure make(const uint32_t x){
            Procedure p;
            p.len = u8ptr_push_varuint(p.buf.begin(), p.buf.end(), x) - p.buf.begin();
            return p;
        }

        constexpr uint16_t backward() const {
            auto cursor = buf.begin();
            const auto r = u8ptr_try_pop_varuint(cursor, buf.end());
            [[assume(cursor - buf.begin() == ssize_t(len))]];
            return r;
        }
    };

    {
        static constexpr auto p = Procedure::make(0x7f);

        static_assert(p.len == 1);
        static_assert(p.buf[0] == 0x7f);
        static_assert(p.backward() == 0x7f);
    }


    {
        static constexpr auto p = Procedure::make(128);

        static_assert(p.len == 2);
        static_assert(p.buf[0] == 0x80);
        static_assert(p.buf[1] == 0x01);
        static_assert(p.backward() == 128);
    }

    {
        static constexpr auto p = Procedure::make(65535);

        static_assert(p.len == 3);
        static_assert(p.buf[0] == 0xff);
        static_assert(p.buf[1] == 0xff);
        static_assert(p.buf[2] == 3);
        static_assert(p.backward() == 65535);
    }
}



}