#include<stdio.h>
#include<stdlib.h>

struct GPIO{
	 unsigned int MODER  : 2;
    unsigned int OTYPER : 1;
    unsigned int OSPEEDR: 2;
    unsigned int PUPDR  : 2;
    unsigned int ODR    : 1;
};

void gpio_init(struct GPIO *g){ g->MODER=1; g->OTYPER=0; g->OSPEEDR=3; g->PUPDR=1; g->ODR=0; }
void gpio_set(struct GPIO *g){ g->ODR=1; }
void gpio_reset(struct GPIO *g){ g->ODR=0; }
void gpio_toggle(struct GPIO *g){ g->ODR^=1; }

int main (void)
{
	  struct GPIO g;
	  union GPIO_U{
	  	struct GPIO bits;
	  	unsigned int raw;
	  };
	  printf("======== 1. 位域有多大 ========\n");
printf("sizeof = %d\n", (int)sizeof(struct GPIO));
printf("\n======== 2. 控制引脚 ========\n");
gpio_init(&g);
printf("init   : ODR=%u\n", g.ODR);
gpio_set(&g);
printf("set    : ODR=%u\n", g.ODR);
gpio_reset(&g);
printf("reset  : ODR=%u\n", g.ODR);
gpio_set(&g);
gpio_toggle(&g);
printf("toggle : ODR=%u\n", g.ODR);
    printf("\n======== 3. 超范围赋值 ========\n");
    g.MODER = 5;
    printf("MODER=5 -> %u\n", g.MODER);
    g.ODR = 3;
    printf("ODR=3   -> %u\n", g.ODR);
    printf("\n======== 5. union 双视角 ========\n");
    union GPIO_U u;
    u.raw = 0;
    u.bits.ODR = 1;
    printf("raw = %08X\n", u.raw);
}
