#include<stdio.h>
#include<stdlib.h>

typedef struct Node{
	int data;
	struct Node*next;
} Node; 
void free_list(struct Node*head)

{
	Node*next;
	while(head!=NULL)
	{	
	next=head->next;
		free(head);
		head=next;
	}
	
}


Node *creat(Node*head,int v)
{
	Node*p=malloc(sizeof(Node));
	p->data=v;
	p->next=head;
	
	return p;
}
int main (void)
{
Node*n=NULL;
	
	n=creat(n,2);
		n=creat(n,3);
		Node*p=n;
		while(p!=NULL)
	{
		printf("%d",p->data);
		p=p->next;
		}	
		free_list(n);
		
		n=NULL;
		
		return 0;

}
