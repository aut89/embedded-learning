
#include<stdio.h>
#include<stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

// 函数原型
Node* push_front(Node* head, int v);
Node* push_back(Node* head, int v);
void print(Node* head);
Node* find(Node* head, int v);
Node* delete_value(Node* head, int v);
Node* pop_front(Node* head);
void free_list(Node* head);

Node* push_front(Node* head, int v)
{
    Node* p = (Node*)malloc(sizeof(Node));
    if (p == NULL)
        return head;

    p->data = v;
    p->next = head;
    return p;
}

Node* push_back(Node* head, int v)
{
    Node* p = (Node*)malloc(sizeof(Node));
    if (p == NULL)
        return head;

    p->data = v;
    p->next = NULL;

    if (head == NULL)
        return p;

    Node* last = head;
    while (last->next != NULL)
        last = last->next;

    last->next = p;
    return head;
}

void print(Node* head)
{
    Node* n = head;
    while (n != NULL)
    {
        printf("%d ", n->data);
        n = n->next;
    }
    printf("\n");
}

struct Node*delete_value(struct Node*head,int v)
{
	if(head==NULL) return NULL;
	if(head->data==v) return pop_front(head);
	
	Node*prev=head;
	Node*cur=head->next;
	
	while(cur!=NULL)
	{
		if(cur->data==v)
		{
			prev->next=cur->next;
			free(cur);
			return head;	 
		}
		
		prev=cur;
		cur=cur->next;
	}
	return head;
}




Node* find(Node* head, int v)
{
    Node* p = head;
    while (p != NULL)
    {
        if (p->data == v)
            return p;
        p = p->next;
    }
    return NULL;
}

Node* pop_front(Node* head)
{
    if (head == NULL)
        return NULL;
    Node* next = head->next;
    free(head);
    return next;
}



void free_list(Node* head)
{
    while (head != NULL)
    {
        Node* next = head->next;
        free(head);
        head = next;
    }
}

int main(void)
{
    Node* i = NULL;
    i = push_front(i, 2);
    i = push_front(i, 4);
    i = push_front(i, 6);

    i = push_back(i, 3);
    i = push_back(i, 7);

    i = pop_front(i);     // 删掉 6
    i = delete_value(i, 4); // 删掉 4
    i = delete_value(i, 8); // 不存在，无变化

    print(i);
    free_list(i);
    i = NULL;
    return 0;
}

