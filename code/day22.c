#include<stdio.h>

struct Point {
 int x; 
 int y;
};

void set_x(struct Point p)
{
	p.x=99;
}


void set_x_p(struct Point*p)
{
		p->x=99;
}




void swap(int *a, int *b)
{
	int c=0;
	c=*a;
	*a=*b;
	*b=c; 
}


void swap_bad(int d,int f)
{
	int i=0;
	i=d;
	d=f;
	f=i;
}


int main (void)
{	int a = 1;
    int d = 1;
    int b = 3, f = 2;
	swap(&a,&b);
	swap_bad(d,f);
	printf("%d %d\n",a,b);
	printf("%d %d\n",d,f);
	
	
	struct Point p1 = {10, 20};
    struct Point p2 = {10, 20};

    set_x(p1);         // 值传递，p1.x 不变
    set_x_p(&p2);      // 指针传递，p2.x 改成 99
	printf("%d " ,p1.x);
	printf("%d ",p2.x);
	return 0;
}

