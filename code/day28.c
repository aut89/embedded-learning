#include<stdio.h>
#include<stdlib.h>

typedef struct Node{
	int data;
	struct Node*next;
} Node;

Node*push_pront(struct Node*head,int v)
{
	Node*p=(Node*)malloc(sizeof(Node));
	if(p==NULL) return head;
	
	p->data=v;
	p->next=head;
	
	return p;
}


Node*push_back(struct Node*head,int v)
{
	Node*p=(Node*)malloc(sizeof(Node));
	if(p==NULL) return head;
	
	p->data=v;
	p->next=NULL;
	
	if(head==NULL) return p;
	
	Node*last=head;
	while(last->next!=NULL)
	last=last->next;
	
	last->next=p;
	return head;
	
}

Node*print(Node*head)
{
	Node*n=head;
	while(n!=NULL)
	{
		printf("%d ",n->data);
		n=n->next;
	}
	printf("\n");
	
}

struct Node*pop_front(struct Node*head)
{
	if(head==NULL) return NULL;
	struct Node*next=head->next;
	free(head);
	return next;
	
}


void free_list(struct Node*head)
{	

	while(head!=NULL)
	{
		struct Node*next=head->next;
		free(head);
		head=next;
	}
}
int main (void)
{
	Node*i=NULL;
	i=push_pront(i,2);
		i=push_pront(i,4);
		i=push_pront(i,6);
	
	i=push_back(i,3);
		i=push_back(i,7);
		
		
		i=pop_front(i);
		
		print(i);
		free_list(i); 
		i = NULL;
		return 0;
	
}

