#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

int list_len(struct Node*head)
{
	int n=0;
	for(;head!=NULL;head=head->next)
	n++;
	return n;
}
int main(void)
{
struct Node *a = malloc(sizeof(struct Node));
struct Node *b = malloc(sizeof(struct Node));   
struct Node *c = malloc(sizeof(struct Node));     // ← 新

a->data = 1;
a->next = b;                                        // ← 改（原来是 NULL）


b->data = 2;                                        // ← 新
b->next = c;                                     // ← 新

c->data=3;
c->next=NULL;


struct Node*p;
for(p=a;p!=NULL;p=p->next)
{
	 printf("%d ", p->data);
}
 printf("长度 = %d\n", list_len(a));

free(a);
free(b); 
free(c);                           // ← 新
a = NULL;
b = NULL;
c = NULL;
    return 0;
}
