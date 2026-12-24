
#include<stdio.h>
#include<stdlib.h>
typedef struct Node{
	int data;
	struct Node*next;
} Node;

Node*push_pront(struct Node*head,int v)
{
	Node*p=malloc(sizeof(Node));
	
	if(p==NULL) return head;
	
	p->data=v;
	p->next=head;
	
	return p; 
}


print(Node*head)
{
	Node*c=head;
	while(c!=NULL)
	{
		printf("%d ",c->data);
		c=c->next;
	}
	printf("\n");
 } 
 

int main (void)
{
	Node*n=NULL;
	n=push_pront(n,2);
	
	n=push_pront(n,1);
	print(n);
	return 0;	
}
