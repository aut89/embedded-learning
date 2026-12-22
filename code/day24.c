#include<stdio.h>
#include<stdlib.h>
int main (void)
{
	
	int i;
	int n;
	int sum=0;
	scanf("%d",&n);
int *p=malloc(n*sizeof(int));
if(p==NULL)
{ printf("内存不足\n"); return 1;
}


for(i=0;i<n;i++)
{
	scanf("%d",&p[i]);
	
 } 

for(i=0;i<n;i++)
{
	
	printf("%d ",*(p+i));
	sum=sum+p[i];
}
printf("%d",sum);
printf(" avg=%.2f",(double)sum/n);
free(p);
return 0;
}
