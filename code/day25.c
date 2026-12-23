#include<stdio.h>
#include<stdlib.h>

int main (void)
{	int i;
int*p=malloc(3*sizeof(int));
if(p==NULL)
{
printf("当前内存不足");
return 1;
}
for(i=0;i<3;i++)
{

scanf("%d",&p[i]);

}
for(i=0;i<3;i++)
{
printf("前三个内存的数：%d\n",p[i]);
}


int*q=realloc(p,6*sizeof(int));
if(q==NULL)
{
printf("当前内存不足");
return 1;
}

p=q;

for(i=0;i<3;i++)
{

scanf("%d",&q[3+i]);

}

for(i=0;i<3;i++)
{
	printf("后三个内存的数：%d\n",q[3+i]);
}

for(i=0;i<6;i++)
{
printf("%d",q[i]);
}
free(p);
p=NULL;
return 0;

}
