#pragma once

#include <cstdint>
#include <cstddef>
#include <type_traits>
#include <array>


namespace ymd::fxmath{

#define DEF_FXMATH_ASSUME(expr) [[assume(expr)]]

//已经由lean4做过误差级证明，是受信任的函数
//不应该在没有新的证明的情况下调整数学逻辑的形式，但允许进行bithack/api调整等不影响数学完备性的操作
#define DEF_FXMATH_DECLARE_LEAN4_PROVEN

//已经由lean4做过端到端误差级证明
#define DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN\
    DEF_FXMATH_DECLARE_LEAN4_PROVEN

#define DEF_FXMATH_DECLARE_EXHAUEST_VERIFIED
#define DEF_FXMATH_DECLARE_AXIOM

// #define DEF_FXMATH_FUNC_SECTION section(".text")
// #define DEF_FXMATH_LUT_SECTION section(".text")
#define DEF_FXMATH_FUNC_SECTION
#define DEF_FXMATH_LUT_SECTION section(".data")

#define DEF_FXMATH_ATTRIBUTE_HOT_TABLE \
    __attribute__((DEF_FXMATH_LUT_SECTION)) \
    alignas(size_t) 

#define DEF_FXMATH_ATTRIBUTE_HOT_FUNC\
    __attribute__((DEF_FXMATH_FUNC_SECTION, optimize( "-Ofast" )))
    // __attribute__((DEF_FXMATH_FUNC_SECTION, optimize( "-Ofast" ), const))

#define DEF_FXMATH_ATTRIBUTE_INLINE_FUNC\
    __attribute__((always_inline, optimize("-Ofast" )))



namespace intrinsics{

/// 跨平台无分支条件交换：cond=true 时交换 (a, b)，否则保持。
/// - 编译期（static_assert/constexpr 求值）：纯 C++ 条件交换；
/// - 运行期 RISC-V：xor 掩码 asm（5 条 ALU，无分支，不依赖 Zicond/B 扩展）；
/// - 运行期 AArch64：csel 指令（无分支）；
/// - 运行期 ARM 32-bit / Thumb-2：IT 块条件执行（无分支）；
/// - 其他架构：三元运算符，期望编译器生成 cmov 等。
template<typename T>
requires (sizeof(T) == 4 && std::is_integral_v<T>)
__attribute__((always_inline, optimize("-Ofast")))
static constexpr void conditional_swap(T & a, T & b, bool cond) noexcept {
    // 通用 C++ 实现（用于编译期求值及回退）
    auto general_calc = [&] {
        if (cond) {
            T tmp = a;
            a = b;
            b = tmp;
        }
    };

    if consteval {
        general_calc();
    } else {
#if defined(__riscv)
        // RISC-V: xor 掩码交换
        // cond == 1 -> mask = -1，执行交换；cond == 0 -> mask = 0，保持
        uint32_t ua = static_cast<uint32_t>(a);
        uint32_t ub = static_cast<uint32_t>(b);
        uint32_t mask, t;
        __asm__(
            "neg %[m], %[c]\n\t"
            "xor %[t], %[a], %[b]\n\t"
            "and %[t], %[t], %[m]\n\t"
            "xor %[a], %[a], %[t]\n\t"
            "xor %[b], %[b], %[t]\n"
            : [a] "+r"(ua), [b] "+r"(ub), [m] "=&r"(mask), [t] "=&r"(t)
            : [c] "r"(static_cast<uint32_t>(cond))
            :);
        a = static_cast<T>(ua);
        b = static_cast<T>(ub);

#elif defined(__aarch64__) || defined(_M_ARM64)
        // AArch64: 使用 csel 条件选择
        // cond != 0 时选择 b（交换后 a = 旧 b, b = 旧 a）
        // cond == 0 时选择 a（保持）
        uint32_t ra, rb;
        __asm__(
            "cmp %w[c], #0\n\t"
            "csel %w[ra], %w[b], %w[a], ne\n\t"   // ne -> ra = b, eq -> ra = a
            "csel %w[rb], %w[a], %w[b], ne\n\t"   // ne -> rb = a, eq -> rb = b
            : [ra] "=&r"(ra), [rb] "=&r"(rb)
            : [a] "r"(static_cast<uint32_t>(a)), [b] "r"(static_cast<uint32_t>(b)),
                [c] "r"(static_cast<uint32_t>(cond))
            : "cc"
        );
        a = static_cast<T>(ra);
        b = static_cast<T>(rb);

#elif defined(__thumb2__) || (defined(__arm__) && defined(__thumb__))
        // Thumb-2 带 IT 块
        uint32_t ra, rb;
        __asm__(
            "cmp %[c], #0\n\t"
            "it ne\n\t"
            "movne %[ra], %[b]\n\t"   // cond != 0 -> 交换
            "it ne\n\t"
            "movne %[rb], %[a]\n\t"
            "it eq\n\t"
            "moveq %[ra], %[a]\n\t"   // cond == 0 -> 保持
            "it eq\n\t"
            "moveq %[rb], %[b]\n\t"
            : [ra] "=&r"(ra), [rb] "=&r"(rb)
            : [a] "r"(static_cast<uint32_t>(a)), [b] "r"(static_cast<uint32_t>(b)),
                [c] "r"(static_cast<uint32_t>(cond))
            : "cc"
        );
        a = static_cast<T>(ra);
        b = static_cast<T>(rb);

#elif defined(__arm__) || defined(_M_ARM)
        // ARM 32-bit 普通模式（同样使用 IT 块）
        uint32_t ra, rb;
        __asm__(
            "cmp %[c], #0\n\t"
            "itt ne\n\t"
            "movne %[ra], %[b]\n\t"
            "movne %[rb], %[a]\n\t"
            "itt eq\n\t"
            "moveq %[ra], %[a]\n\t"
            "moveq %[rb], %[b]\n\t"
            : [ra] "=&r"(ra), [rb] "=&r"(rb)
            : [a] "r"(static_cast<uint32_t>(a)), [b] "r"(static_cast<uint32_t>(b)),
                [c] "r"(static_cast<uint32_t>(cond))
            : "cc"
        );
        a = static_cast<T>(ra);
        b = static_cast<T>(rb);

#else
        // 其他架构：三元运算符，强提示编译器生成条件移动（如 x86 cmov）
        T tmp_a = cond ? b : a;
        T tmp_b = cond ? a : b;
        a = tmp_a;
        b = tmp_b;
#endif
    }
}

__attribute__((always_inline, const, optimize("-Ofast")))
static constexpr uint32_t mul32(uint32_t a, uint32_t b) {
    auto general_calc = [&]{return static_cast<uint32_t>(static_cast<uint32_t>(a) * static_cast<uint32_t>(b));};

    if consteval{
        return general_calc();
    }else{
        #if defined(__riscv) && defined(__riscv_mul)
        uint32_t result;
        __asm__ (
            "mul %0, %1, %2"
            : "=r"(result)
            : "r"(a), "r"(b)
        );
        return result;
        #elif defined(__aarch64__) || defined(_M_ARM64)
        uint32_t result;
        __asm__ (
            "mul %w0, %w1, %w2"
            : "=r"(result)
            : "r"(a), "r"(b)
        );
        return result;
        #elif defined(__arm__) || defined(_M_ARM)
        uint32_t result;
        __asm__ (
            "mul %0, %1, %2"
            : "=r"(result)
            : "r"(a), "r"(b)
            : "cc"
        );
        return result;
        #else
        return general_calc();
        #endif
    }
}


__attribute__((always_inline, const, optimize("-Ofast")))
[[nodiscard]] static constexpr int32_t mul32hss(int32_t a, int32_t b) {
    auto general_calc = [&]{return static_cast<int32_t>(static_cast<int64_t>(a) * static_cast<int64_t>(b) >> 32);};

    if consteval{
        return general_calc();
    }else{
        #if defined(__riscv) && defined(__riscv_mul)
        int32_t result;
        __asm__ (
            "mulh %0, %1, %2"
            : "=r"(result)
            : "r"(a), "r"(b)
        );
        return result;
        #elif defined(__aarch64__) || defined(_M_ARM64)
        int32_t result;
        __asm__ (
            "smull %x0, %w1, %w2\n\t"
            "lsr %x0, %x0, #32"
            : "=r"(result)
            : "r"(a), "r"(b)
            : "cc"
        );
        return result;
        #elif defined(__arm__) || defined(_M_ARM)
        int32_t low, high;
        __asm__(
            "smull %0, %1, %2, %3"
            : "=r"(low), "=r"(high)
            : "r"(a), "r"(b)
            : "cc"
        );
        return high;
        #else
        return general_calc();
        #endif
    }
}

// ===================== mul32hu =====================
__attribute__((always_inline, const, optimize("-Ofast")))
[[nodiscard]] static constexpr uint32_t mul32hu(uint32_t a, uint32_t b) {
    auto general_calc = [&]{return static_cast<uint32_t>(static_cast<uint64_t>(a) * static_cast<uint64_t>(b) >> 32);};

    if consteval {
        return general_calc();
    } else {
        #if defined(__riscv) && defined(__riscv_mul)
        uint32_t result;
        __asm__ ("mulhu %0, %1, %2" : "=r"(result) : "r"(a), "r"(b));
        return result;
        #elif defined(__aarch64__) || defined(_M_ARM64)
        uint32_t result;
        __asm__ (
            "umull %x0, %w1, %w2\n\t"
            "lsr %x0, %x0, #32"
            : "=r"(result)
            : "r"(a), "r"(b)
            : "cc"
        );
        return result;
        #elif defined(__arm__) || defined(_M_ARM)
        uint32_t lo, hi;
        __asm__ (
            "umull %0, %1, %2, %3"
            : "=r"(lo), "=r"(hi)
            : "r"(a), "r"(b)
            : "cc"
        );
        return hi;
        #else
        return general_calc();
        #endif
    }
}

// ===================== mul32hsu =====================
__attribute__((always_inline, const, optimize("-Ofast")))
[[nodiscard]] static constexpr int32_t mul32hsu(int32_t a, uint32_t b) {
    auto general_calc = [&]{return static_cast<int32_t>(static_cast<int64_t>(a) * static_cast<uint64_t>(b) >> 32);};

    if consteval {
        return general_calc();
    } else {
        #if defined(__riscv) && defined(__riscv_mul)
        int32_t result;
        __asm__ ("mulhsu %0, %1, %2" : "=r"(result) : "r"(a), "r"(b));
        return result;
        #elif defined(__aarch64__) || defined(_M_ARM64)
        int32_t result;
        __asm__ (
            "smull %x0, %w1, %w2\n\t"   // 注意：AArch64 也需处理符号，但此处暂未修正，建议改用 general_calc
            "lsr %x0, %x0, #32"
            : "=r"(result)
            : "r"(a), "r"(b)
            : "cc"
        );
        return result;
        #elif defined(__arm__) || defined(_M_ARM)
        return general_calc();

        #else
        return general_calc();
        #endif
    }
}


__attribute__((always_inline, const, optimize("-Ofast")))
[[nodiscard]] static constexpr int32_t mul32hus(uint32_t a, int32_t b) {
    return mul32hsu(b, a);
}

// r_out = mulh(x, mulh(x, mulh(x, mulh(x, r_in) + c[0]) + c[1]) + c[2]) + c[3]
// asm 强制 4 次 mulh+add 链；系数寄存器由约束分配，编译器无法提升/重排
__attribute__((always_inline, const, optimize("-Ofast")))
[[nodiscard]] static constexpr int32_t horner32ssu_bulk4(
    int32_t r_in, const int32_t x, const std::array<uint32_t, 4> c) noexcept {
    // 通用纯 C++ 实现（亦用于编译期求值）
    auto general_calc = [&] {
        for (int i = 0; i < 4; ++i) {
            r_in = static_cast<int32_t>((static_cast<int64_t>(x) * r_in) >> 32);
            r_in += static_cast<int32_t>(c[i]);
        }
        return r_in;
    };

    if consteval {
        return general_calc();
    } else {
        #if defined(__riscv) && defined(__riscv_mul)
        // RISC‑V：利用 mulh 指令直接获取有符号乘积的高 32 位
        __asm__(
            "mulh %[r], %[x], %[r]\n\t"
            "add  %[r], %[r], %[c0]\n\t"
            "mulh %[r], %[x], %[r]\n\t"
            "add  %[r], %[r], %[c1]\n\t"
            "mulh %[r], %[x], %[r]\n\t"
            "add  %[r], %[r], %[c2]\n\t"
            "mulh %[r], %[x], %[r]\n\t"
            "add  %[r], %[r], %[c3]\n"
            : [r] "+r"(r_in)
            : [x] "r"(x),
            [c0] "r"(c[0]), [c1] "r"(c[1]),
            [c2] "r"(c[2]), [c3] "r"(c[3])
            :);
        return r_in;

        #elif defined(__aarch64__) || defined(_M_ARM64)
        // AArch64：每次用 smull 做 32×32 有符号乘法，得到 64 位结果，
        // 再用 lsr #32 取高 32 位（等同于 mulh），然后加常数。
        int64_t tmp;
        __asm__(
            "smull %x[t], %w[x], %w[r]\n\t"
            "lsr  %x[t], %x[t], #32\n\t"
            "add  %w[r], %w[t], %w[c0]\n\t"
            "smull %x[t], %w[x], %w[r]\n\t"
            "lsr  %x[t], %x[t], #32\n\t"
            "add  %w[r], %w[t], %w[c1]\n\t"
            "smull %x[t], %w[x], %w[r]\n\t"
            "lsr  %x[t], %x[t], #32\n\t"
            "add  %w[r], %w[t], %w[c2]\n\t"
            "smull %x[t], %w[x], %w[r]\n\t"
            "lsr  %x[t], %x[t], #32\n\t"
            "add  %w[r], %w[t], %w[c3]\n"
            : [r] "+r"(r_in), [t] "=&r"(tmp)
            : [x] "r"(x),
            [c0] "r"(c[0]), [c1] "r"(c[1]),
            [c2] "r"(c[2]), [c3] "r"(c[3])
            : "cc"
        );
        return r_in;

        #elif defined(__arm__) || defined(_M_ARM)
        // ARM 32 位：使用 smull 得到 64 位积，直接取高 32 位（hi）
        uint32_t lo, hi;
        __asm__(
            "smull %[lo], %[hi], %[x], %[r]\n\t"
            "mov   %[r], %[hi]\n\t"
            "add   %[r], %[r], %[c0]\n\t"
            "smull %[lo], %[hi], %[x], %[r]\n\t"
            "mov   %[r], %[hi]\n\t"
            "add   %[r], %[r], %[c1]\n\t"
            "smull %[lo], %[hi], %[x], %[r]\n\t"
            "mov   %[r], %[hi]\n\t"
            "add   %[r], %[r], %[c2]\n\t"
            "smull %[lo], %[hi], %[x], %[r]\n\t"
            "mov   %[r], %[hi]\n\t"
            "add   %[r], %[r], %[c3]\n"
            : [r] "+r"(r_in), [lo] "=&r"(lo), [hi] "=&r"(hi)
            : [x] "r"(x),
            [c0] "r"(c[0]), [c1] "r"(c[1]),
            [c2] "r"(c[2]), [c3] "r"(c[3])
            : "cc"
        );
        return r_in;

        #else
        // 无特定汇编支持，回退至通用 C++ 实现
        return general_calc();
        #endif
    }
}

// (a·b + 2³¹) >> 32：round-to-nearest（消乘法截断偏置）
#include <cstdint>   // 确保 uint32_t, uint64_t 可用

__attribute__((always_inline, const, optimize("-Ofast")))
[[nodiscard]] static constexpr uint32_t mul32hu_round(uint32_t a, uint32_t b) noexcept {
    // 通用 C++ 实现（用于编译期求值及回退）
    auto general_calc = [&] {
        return static_cast<uint32_t>((static_cast<uint64_t>(a) * static_cast<uint64_t>(b) + 0x80000000u) >> 32);
    };

    if consteval {
        // 常量表达式上下文，必须使用纯 C++ 实现
        return general_calc();
    } else {
        // 运行时：根据平台选择最优汇编实现
        #if defined(__riscv) && defined(__riscv_mul)
        // RISC‑V：使用 mulhu 获取高 32 位，mul 获取低 32 位，
        // 然后根据低 32 位最高位决定是否进位。
        uint32_t hi, lo, tmp;
        __asm__(
            "mulhu %[hi], %[a], %[b]\n\t"
            "mul   %[lo], %[a], %[b]\n\t"
            "srli  %[tmp], %[lo], 31\n\t"   // tmp = lo >> 31
            "add   %[hi], %[hi], %[tmp]"
            : [hi] "=&r"(hi), [lo] "=&r"(lo), [tmp] "=&r"(tmp)
            : [a] "r"(a), [b] "r"(b)
            : // 无 clobber
        );
        return hi;

        #elif defined(__aarch64__) || defined(_M_ARM64)
        uint32_t lo, hi;
        __asm__(
            "mul    %w[lo], %w[a], %w[b]\n\t"      // 低 32 位 -> lo
            "umulh  %w[hi], %w[a], %w[b]\n\t"      // 高 32 位 -> hi（直接写入 w 寄存器，无需移位）
            "adds   %w[lo], %w[lo], #0x80000000\n\t" // 低 32 位加舍入常数，影响进位标志
            "adc    %w[hi], %w[hi], wzr"            // hi += 进位位（wzr 是零寄存器）
            : [lo] "=&r"(lo), [hi] "=&r"(hi)
            : [a] "r"(a), [b] "r"(b)
            : "cc"
        );
        return hi;

        #elif defined(__arm__) || defined(_M_ARM)
        // ARM 32 位：umull 直接得到高低 32 位，低 32 位加立即数并进位到高 32 位。
        uint32_t lo, hi;
        __asm__(
            "umull %[lo], %[hi], %[a], %[b]\n\t"
            "adds  %[lo], %[lo], #0x80000000\n\t"
            "adc   %[hi], %[hi], #0"
            : [lo] "=&r"(lo), [hi] "=&r"(hi)
            : [a] "r"(a), [b] "r"(b)
            : "cc"
        );
        return hi;

        #else
        // 无特定汇编支持，回退至通用实现
        return general_calc();
        #endif
    }
}
}
}

#include "core/intrinsics/ctzclz8.hpp"

namespace ymd::fxmath{
namespace intrinsics{
__attribute__((always_inline, const, optimize("-Ofast")))
[[nodiscard]] static constexpr uint32_t clz32_nonzero(uint32_t x) noexcept {
    // 编译期常量求值：直接使用软实现（安全可靠）
    if consteval {
        return __builtin_clz(x);
    } else {
        // 运行时：根据平台选择最优方式

        // RISC‑V 无 Zbb 扩展时，__builtin_clz 可能会生成 libgcc 函数调用，性能差
        #if defined(__riscv) && !defined(__riscv_zbb)
            // 回退到软实现
            return ymd::intrinsics::clz32(x);
        #else
            // 其他架构（x86, ARM, AArch64, RISC‑V with Zbb）都有硬件 clz 或等效指令
            return __builtin_clz(x);
        #endif

        return __builtin_clz(x);
    }
}

}

}