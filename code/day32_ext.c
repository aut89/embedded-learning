#include <stdio.h>

/* ============================================================
 * 第 32 天扩展：嵌入式里真正会用到的位操作
 *   1. 宏写法（生产代码基本都用宏，不用函数）
 *   2. 掩码：一次改连续几位，别的位不动
 *   3. 32 位寄存器 + 第 31 位的坑（1 与 1u 的区别）
 *   4. 模拟 STM32 的 ODR / BSRR
 * ============================================================ */

/* ---------- 1. 宏 ---------- */
#define BIT(n)              (1u << (n))
#define SET_BIT(reg, n)     ((reg) |=  BIT(n))
#define CLEAR_BIT(reg, n)   ((reg) &= ~BIT(n))
#define TOGGLE_BIT(reg, n)  ((reg) ^=  BIT(n))
#define READ_BIT(reg, n)    (((reg) >> (n)) & 1u)

/* ---------- 2. 掩码 ---------- */
/* 取出低 width 位全 1 的掩码：width=4 -> 0x0F */
#define MASK(width)         ((1u << (width)) - 1u)

/* 把 reg 的 [shift + width - 1 : shift] 这几位置成 value，其他位保留 */
#define FIELD_SET(reg, shift, width, value)                              \
    ((reg) = ((reg) & ~(MASK(width) << (shift)))                         \
             | (((value) & MASK(width)) << (shift)))

/* 把 reg 的这几位移出来，变成一个普通数字 */
#define FIELD_GET(reg, shift, width)   (((reg) >> (shift)) & MASK(width))

int main(void)
{
    /* ---------- 1. 宏 ---------- */
    unsigned char r = 0;

    SET_BIT(r, 3);    printf("SET_BIT(3)     -> %02X\n", r);   /* 08 */
    SET_BIT(r, 0);    printf("SET_BIT(0)     -> %02X\n", r);   /* 09 */
    CLEAR_BIT(r, 3);  printf("CLEAR_BIT(3)   -> %02X\n", r);   /* 01 */
    TOGGLE_BIT(r, 0); printf("TOGGLE_BIT(0)  -> %02X\n", r);   /* 00 */
    printf("READ_BIT(2)    -> %u\n", READ_BIT(r, 2));           /* 0 */

    /* ---------- 2. 掩码：改连续 4 位 ---------- */
    unsigned int cfg = 0xFFFF0000;
    printf("\ncfg before     -> %08X\n", cfg);

    FIELD_SET(cfg, 4, 4, 0xA);          /* 第 4..7 位 = 1010 */
    printf("FIELD_SET(4,4,A) -> %08X\n", cfg);

    printf("FIELD_GET(4,4) -> %X\n", FIELD_GET(cfg, 4, 4));   /* A */

    /* ---------- 3. 32 位 + 第 31 位 ---------- */
    printf("\n1  << 31 = %d   <- 有符号，溢出，结果不可靠\n", 1 << 31);
    printf("1u << 31 = %u   <- 无符号，正确\n", 1u << 31);

    unsigned int big = 0;
    SET_BIT(big, 31);
    printf("SET_BIT(31)  -> %08X\n", big);

    /* ---------- 4. 模拟 STM32 的 ODR / BSRR ---------- */
    unsigned int ODR  = 0;      /* 输出数据寄存器：每位控制一个引脚 */

    ODR |= (1u << 3);           /* 直接把 PA3 拉高，其他脚不动 */
    ODR |= (1u << 5);
    printf("\nODR after set 3,5 -> %08X\n", ODR);            /* 28 */

    ODR &= ~(1u << 3);          /* 把 PA3 拉低 */
    printf("ODR after clr 3   -> %08X\n", ODR);              /* 20 */

    /* BSRR：写 1 生效的专用寄存器，不用读-改-写 */
    unsigned int BSRR = 0;
    BSRR |= (1u << 3);          /* bsrr 低 16 位置 1 -> 拉高 */
    printf("BSRR set 3        -> %08X\n", BSRR);

    return 0;
}
