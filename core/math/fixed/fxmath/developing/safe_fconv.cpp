#include <cstdint>
#include <cstddef>
#include <bit>
#include <limits>
#include <utility>

namespace ymd::math{

template<typename T, uint32_t FLAGS>
struct Suspect;

template<typename Trait, typename T>
struct ImplFor{

};

template<typename T>
struct SuspectJailbreakPanicer{

    template<uint32_t FLAGS>
    [[noreturn]]
    static void call(const Suspect<T, FLAGS> self){
        __builtin_trap();
    }
};



template<typename T, uint32_t FLAGS>
struct [[nodiscard]] alignas(T) Suspect /* final */ {
    using Self = Suspect<T, FLAGS>;

    T value;
    uint32_t status;

    template<uint32_t FLAG, typename Fn>
    requires(std::has_single_bit(FLAG))
    constexpr auto bailout(Self self, Fn && fn) const noexcept {
        if(self.status & FLAG){
            self.value = std::forward<Fn>(fn)();
            self.status &= ~(FLAG);
        }
        return Suspect<T, FLAGS & (~FLAG)>{self.value, self.status};
    }

    template<uint32_t FLAG_MASK>
    constexpr auto jailbreak(Self self){
        if(self.status & FLAG_MASK){
            SuspectJailbreakPanicer<T>::template call<FLAGS>(self);
        }
        return Suspect<T, FLAGS & (~FLAG_MASK)>{self.value, self.status};
    }

    constexpr T discharge(Self self) const noexcept 
        requires(FLAGS == 0) 
    {
        return value;
    }
};

};

namespace {

struct alignas(size_t) [[nodiscard]] FixedMetaInfo final{
    uint8_t q_num;
    bool is_signed;
};

struct FloatToFixed32ErrFLags{
    enum class Kind:uint32_t{
        Nan,
        Overflow,
        Underflow
    };

    uint32_t bits;
};

struct FloatToFixed32ConvResult{
    using Self = FloatToFixed32ConvResult;

    uint32_t underlying_bits;
    FloatToFixed32ErrFLags err_flags;

    constexpr bool has_err(){
        return err_flags.bits != 0;
    }


    static constexpr Self from_nan(){
        Self self;
        self.err_flags.bits = 0;
        return self;
    }

    static constexpr Self from_underflow(){
        Self self;
        self.err_flags.bits = 0;
        return self;
    }

    static constexpr Self from_exponent_too_big(const bool signbit){
        Self self;
        self.err_flags.bits = 0;
        return self;
    }

    static constexpr Self from_outofrange(const bool signbit){
        Self self;
        self.err_flags.bits = 0;
        return self;
    }

    static constexpr Self from_overflow(){
        Self self;
        self.err_flags.bits = 0;
        return self;
    }

    static constexpr Self from_zero(){
        Self self;
        self.err_flags.bits = 0;
        return self;
    }

    static constexpr Self from_underlying_bits(uint32_t bits){
        Self self;
        self.underlying_bits = bits;
        self.err_flags.bits = 0;
        return self;
    }


};

//这段代码没有使用定点格式进行特化，可以动态输入
__attribute__((const, optimize("-Ofast" )))
[[nodiscard]] static constexpr FloatToFixed32ConvResult f32_to_fixedpoint_guarded(const float f32_val, FixedMetaInfo info){
    using ConvResult = FloatToFixed32ConvResult;
    static_assert(sizeof(float) == 4);
    
    // IEEE 754 浮点数常量定义
    constexpr uint32_t SIGN_MASK = 0x80000000U;      // 符号位掩码
    constexpr uint32_t EXPONENT_MASK = 0x7F800000U;  // 指数位掩码
    constexpr uint32_t MANTISSA_MASK = 0x007FFFFFU;  // 尾数位掩码
    constexpr uint32_t EXPONENT_BIAS = 127;          // 指数偏移值
    
    const uint32_t bits = std::bit_cast<uint32_t>(f32_val);
    uint32_t mantissa_bits = (bits & MANTISSA_MASK);

    // 检测 NaN: 指数全为1且尾数非零
    if (((bits & EXPONENT_MASK) == EXPONENT_MASK) && (mantissa_bits) != 0) [[unlikely]]{
        // NaN 输入：返回零作为默认处理
        // 维护说明: 根据IQ数学库设计原则，NaN被视为无效输入，返回零值
        return ConvResult::from_nan();
    }

    const int32_t exponent = static_cast<int32_t>((bits & EXPONENT_MASK) >> 23) - static_cast<int32_t>(EXPONENT_BIAS);
    mantissa_bits |= (1u << 23);

    
    // 检查数值是否超出IQ格式表示范围（过大）
    if (exponent >= static_cast<int32_t>(info.q_num)) [[unlikely]]{
        // 溢出情况：输入数值大于IQ格式最大可表示值
        // 维护说明: 防止转换结果超出int32_t范围导致未定义行为

        const bool is_negative = (bits & SIGN_MASK) != 0;
        return ConvResult::from_exponent_too_big(is_negative);
    }
    
    // 检查数值是否过小（下溢）
    if (exponent < -(static_cast<int32_t>(info.q_num) + 32)) [[unlikely]]{

        // 处理非规格化数: 指数全为0，表示极小数
        if (exponent == -127) [[unlikely]]{
            // 非规格化数输入：返回零
            // 维护说明: 非规格化数表示的数值远小于IQ格式精度，归零处理
            return ConvResult::from_zero();
        }
        // 下溢情况：输入数值小于IQ格式最小可表示精度
        // 维护说明: 避免大量右移操作产生无意义结果，直接返回零
        return ConvResult::from_zero();
    }
    
    // 计算位移量：调整尾数以适应Q格式
    const int32_t right_shift = 23 - exponent - static_cast<int32_t>(info.q_num);


    uint32_t unsigned_result;
    
    if (right_shift >= 0) {
        if(right_shift >= 32) [[unlikely]]{
            return ConvResult::from_zero();
        }else{
            // 右移操作：降低精度以适配Q格式
            unsigned_result = mantissa_bits >> right_shift;
        }
    } else {
        // 左移操作：提高精度以适配Q格式
        const uint32_t left_shift = static_cast<uint32_t>(-right_shift);

        // 检查是否需要过度左移（可能导致溢出）
        if (left_shift > 31) [[unlikely]]{
            // 过度左移情况：结果超出int32_t可表示范围
            // 维护说明: 防止左移操作导致未定义行为，返回边界值
            const bool is_negative = (bits & SIGN_MASK) != 0;
            return ConvResult::from_outofrange(is_negative);
        }
        
        const uint32_t overflow_threshold = (std::numeric_limits<uint32_t>::max() >> left_shift);

        // 检查左移是否会导致溢出
        if (mantissa_bits > overflow_threshold) [[unlikely]]{
            // 溢出情况：左移操作超出uint32_t范围
            // 维护说明: 防止位运算溢出，返回IQ格式边界值
            const bool is_negative = (bits & SIGN_MASK) != 0;
            return ConvResult::from_outofrange(is_negative);
        }
        
        unsigned_result = mantissa_bits << left_shift;
    }
    

    {
        const bool is_negative = (bits & SIGN_MASK) != 0;

        if(info.is_signed){
            if (is_negative) {
                // 处理负数：检查绝对值是否超出范围
                if (unsigned_result >= std::bit_cast<uint32_t>(std::numeric_limits<int32_t>::min())) [[unlikely]] {
                    // 绝对值超出负数范围边界
                    // 维护说明: 防止负数转换时溢出或INT_MIN边界情况
                    return ConvResult::from_underflow();
                }
                return ConvResult::from_underlying_bits(-static_cast<int32_t>(unsigned_result));
            } else {
                // 处理正数：检查是否超出范围
                if (unsigned_result > std::bit_cast<uint32_t>(std::numeric_limits<int32_t>::max())) [[unlikely]] {
                    // 正数超出范围
                    // 维护说明: 防止正数转换时溢出
                    return ConvResult::from_overflow();
                }
                return ConvResult::from_underlying_bits(-static_cast<int32_t>(unsigned_result));
            }
        }else{
            return ConvResult::from_underlying_bits(unsigned_result);
        }
    }

}

}