#include <stdio.h>

/* ============================================================
 * 第 32 天：位操作
 * 一个 unsigned char 就是 8 个开关，位编号从 0 开始（最右边是第 0 位）
 * ============================================================ */

/* 置位：把第 n 位设成 1，别的位不动 */
void set_bit(unsigned char *reg, int n)
{
    *reg |= (1u << n);
}

/* 清零：把第 n 位设成 0，别的位不动 */
void clear_bit(unsigned char *reg, int n)
{
    *reg &= ~(1u << n);
}

/* 翻转：第 n 位是 1 就变 0，是 0 就变 1 */
void toggle_bit(unsigned char *reg, int n)
{
    *reg ^= (1u << n);
}

/* 判断：第 n 位是 1 吗？返回 1 或 0，不改 reg */
int test_bit(unsigned char *reg, int n)
{
    return (*reg >> n) & 1;
}

/* 数一数：这个字节里有几个 1 */
int count_ones(unsigned char *reg)
{
    int count = 0;
    int i;

    for (i = 0; i < 8; i++)
        count += (*reg >> i) & 1;

    return count;
}

int main(void)
{
    unsigned char r = 0;

    printf("%02X ", r);              /* 00 */

    set_bit(&r, 3);
    printf("%02X ", r);              /* 08 */

    set_bit(&r, 0);
    printf("%02X ", r);              /* 09 */

    clear_bit(&r, 3);
    printf("%02X ", r);              /* 01 */

    toggle_bit(&r, 0);
    printf("%02X ", r);              /* 00 */

    printf("%d ", test_bit(&r, 2));  /* 0 */

    r = 0xF0;                        /* 1111 0000 */
    printf("%d\n", count_ones(&r));  /* 4 */

    return 0;
}
