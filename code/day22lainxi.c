#include<stdio.h>

void  swap (int*p,int *a)
{
	int b;
	b=*p;
	*p=*a;
	*a=b;
	
 } 
 
 void swap_bad(int c,int d)
 {
 	int f;
 	f=c;
 	c=d;
 	d=f;
 	
 }
 
 
 
 int main (void)
 {
 	int a=1;
 	int b=2;
 	int c=3,d=4;
 	swap(&a,&b);
 	swap_bad(c,d);
 	printf("%d  %d\n",a,b);
 		printf("%d %d\n",c,d);
 		return 0;
 }
