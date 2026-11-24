#include "memop.h"
#include <stddef.h>

static constexpr int MEMCPY_LITTLEBLOCK_SIZE      = (int)(sizeof(long));
static constexpr int MEMSET_LITTLEBLOCK_SIZE      = (int)(sizeof(long));

// Duff's device: 8-way unrolled word-aligned copy
// Returns advanced dst pointer (for chaining with byte-copy residual)
unsigned long  *copy_aligned_words(unsigned long * __restrict dst,
                                  const unsigned long * __restrict src,
                                  unsigned int num_words) {
    unsigned int n = (num_words + 7) / 8;
    switch (num_words % 8) {
        case 0: do { *dst++ = *src++; [[fallthrough]];
        case 7:      *dst++ = *src++; [[fallthrough]];
        case 6:      *dst++ = *src++; [[fallthrough]];
        case 5:      *dst++ = *src++; [[fallthrough]];
        case 4:      *dst++ = *src++; [[fallthrough]];
        case 3:      *dst++ = *src++; [[fallthrough]];
        case 2:      *dst++ = *src++; [[fallthrough]];
        case 1:      *dst++ = *src++; 
                } while (--n > 0);
    }
    return dst;
}




__attribute__((optimize("no-tree-loop-distribute-patterns")))
void *memcpy(void * __restrict dst, const void * __restrict src, unsigned int count){
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;

    /* 相对对齐：源/目的对 4 同余时，先对齐头部再按字搬运（rv32 无非对齐访存） */
    if ((((unsigned long)d) & 3ul) == (((unsigned long)s) & 3ul)) {
        unsigned int head = (4u - ((unsigned long)d & 3u)) & 3u;
        if (head > count) head = count;
        count -= head;
        switch (head) {
            case 3: d[2] = s[2]; [[fallthrough]];
            case 2: d[1] = s[1]; [[fallthrough]];
            case 1: d[0] = s[0]; [[fallthrough]];
            default: break;
        }
        d += head;
        s += head;

        unsigned long *ld = (unsigned long *)d;
        const unsigned long *ls = (const unsigned long *)s;

        unsigned int n = count >> 2;          /* 整字数量 */
        while (n >= 8) {                      /* 8 字（32 字节）主循环 */
            *ld++ = *ls++; *ld++ = *ls++; *ld++ = *ls++; *ld++ = *ls++;
            *ld++ = *ls++; *ld++ = *ls++; *ld++ = *ls++; *ld++ = *ls++;
            n -= 8;
        }
        switch (n) {                          /* 剩余整字 */
            case 7: *ld++ = *ls++; [[fallthrough]];
            case 6: *ld++ = *ls++; [[fallthrough]];
            case 5: *ld++ = *ls++; [[fallthrough]];
            case 4: *ld++ = *ls++; [[fallthrough]];
            case 3: *ld++ = *ls++; [[fallthrough]];
            case 2: *ld++ = *ls++; [[fallthrough]];
            case 1: *ld++ = *ls++; [[fallthrough]];
            default: break;
        }

        d = (unsigned char *)ld;
        s = (const unsigned char *)ls;

        count &= 3u;                          /* 尾部余字节 */
        switch (count) {
            case 3: d[2] = s[2]; [[fallthrough]];
            case 2: d[1] = s[1]; [[fallthrough]];
            case 1: d[0] = s[0]; [[fallthrough]];
            default: break;
        }
    } else {
        /* 源/目的相对错位，无法按字对齐，退化为逐字节 */
        while (count--) *d++ = *s++;
    }
    return dst;
}




__attribute__((optimize("no-tree-loop-distribute-patterns")))
void *memmove(void *dst, const void *src, size_t count) {
    #define UNALIGNED(X, Y) \
        (((long)(X) & (sizeof(long) - 1)) | ((long)(Y) & (sizeof(long) - 1)))
    
    static const int MEMCPY_BIGBLOCK_SIZE = (sizeof(long) << 2);
    
    char *d = (char *)dst;
    const char *s = (const char *)src;
    int len = (int)count;
    
    /* 反向拷贝：目标在源后面且重叠 */
    if (d > s && d < s + count) {
        /* 从尾部开始 */
        d += len;
        s += len;
        
        /* 块拷贝优化（反向） */
        if (!(len < MEMCPY_BIGBLOCK_SIZE) && !UNALIGNED(s - count, d - count)) {
            long *ld = (long *)d;
            const long *ls = (const long *)s;
            
            /* 处理不对齐的尾部 */
            int tail = len % MEMCPY_LITTLEBLOCK_SIZE;
            while (tail--) {
                *--d = *--s;
                len--;
            }
            
            /* 重新赋值指针 */
            ld = (long *)d;
            ls = (const long *)s;
            
            /* 4倍块反向拷贝 */
            while (len >= MEMCPY_BIGBLOCK_SIZE) {
                *--ld = *--ls;
                *--ld = *--ls;
                *--ld = *--ls;
                *--ld = *--ls;
                len -= MEMCPY_BIGBLOCK_SIZE;
            }
            
            /* 单块反向拷贝 */
            while (len >= MEMCPY_LITTLEBLOCK_SIZE) {
                *--ld = *--ls;
                len -= MEMCPY_LITTLEBLOCK_SIZE;
            }
            
            d = (char *)ld;
            s = (const char *)ls;
        }
        
        /* 逐字节反向拷贝 */
        while (len--) {
            *--d = *--s;
        }
    } 
    /* 正向拷贝：不重叠或目标在源前面 */
    else {
        /* 块拷贝优化（正向） */
        if (!(len < MEMCPY_BIGBLOCK_SIZE) && !UNALIGNED(s, d)) {
            long *ld = (long *)d;
            const long *ls = (const long *)s;
            
            while (len >= MEMCPY_BIGBLOCK_SIZE) {
                *ld++ = *ls++;
                *ld++ = *ls++;
                *ld++ = *ls++;
                *ld++ = *ls++;
                len -= MEMCPY_BIGBLOCK_SIZE;
            }
            
            while (len >= MEMCPY_LITTLEBLOCK_SIZE) {
                *ld++ = *ls++;
                len -= MEMCPY_LITTLEBLOCK_SIZE;
            }
            
            d = (char *)ld;
            s = (const char *)ls;
        }
        
        /* 逐字节正向拷贝 */
        while (len--) {
            *d++ = *s++;
        }
    }
    
    return dst;
    #undef UNALIGNED
}


__attribute__((optimize("no-tree-loop-distribute-patterns")))
void *memset(void *s, int c, unsigned int count){



    #define UNALIGNED(X)    ((long)X & (MEMSET_LITTLEBLOCK_SIZE - 1))
    #define TOO_SMALL(LEN)  ((LEN) < MEMSET_LITTLEBLOCK_SIZE)

    unsigned int i;
    char *m = (char *)s;
    unsigned long buffer;
    unsigned long *aligned_addr;
    unsigned int d = c & 0xff;  /* To avoid sign extension, copy C to an
                                unsigned variable.  */

    if (!TOO_SMALL(count) && !UNALIGNED(s))
    {
        /* If we get this far, we know that n is large and m is word-aligned. */
        aligned_addr = (unsigned long *)s;

        /* Store D into each char sized location in BUFFER so that
         * we can set large blocks quickly.
         */
        if constexpr(MEMSET_LITTLEBLOCK_SIZE == 4){
            buffer = (d << 8) | d;
            buffer |= (buffer << 16);
        }else{
            buffer = 0;
            for (i = 0; i < MEMSET_LITTLEBLOCK_SIZE; i ++)
                buffer = (buffer << 8) | d;
        }

        while (count >= MEMSET_LITTLEBLOCK_SIZE * 4){
            *aligned_addr++ = buffer;
            *aligned_addr++ = buffer;
            *aligned_addr++ = buffer;
            *aligned_addr++ = buffer;
            count -= 4 * MEMSET_LITTLEBLOCK_SIZE;
        }

        while (count >= MEMSET_LITTLEBLOCK_SIZE){
            *aligned_addr++ = buffer;
            count -= MEMSET_LITTLEBLOCK_SIZE;
        }

        /* Pick up the remainder with a bytewise loop. */
        m = (char *)aligned_addr;
    }

    while (count--){
        *m++ = (char)d;
    }

    return s;

#undef UNALIGNED
#undef TOO_SMALL
}
