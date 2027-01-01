#include <stdio.h>
#include <stdlib.h>
#include "ds.h" 

/* ================================================================ */
/*  Day 36 · 闭卷重写                                                */
/*  规则：全程不打开 src/ds.c。卡住就跳过，16 个全写完再翻书对照。    */
/*  编译：mingw32-make rebuild                                       */
/* ================================================================ */

/* ---------- 清单（写完一个划掉一个） ----------
 * 链表 8：
 *   list_push_front  list_push_back  list_pop_front  list_len
 *   list_find        list_delete     list_print      list_free
 * 栈 6：
 *   stack_init  stack_empty  stack_full
 *   stack_push  stack_pop    stack_peek
 * 队列 5：
 *   queue_init  queue_empty  queue_full
 *   queue_push  queue_pop
 * ------------------------------------------------ */
  
  
  
  Node*list_push_front (Node*head,int v)
  {
  	Node*p=malloc(sizeof(Node));
  	if(p==NULL) return head;
  	
  	p->data=v;
  	p->next=head;
  	
  	return p;
  }
  
  
  Node*list_push_back(Node*head,int v)
  {
  	Node*p=malloc(sizeof(Node));
  	if(p==NULL) return head;
  	
  	p->data=v;
  	p->next=NULL;
  	
  	if(head==NULL) return p;
  	
  	Node*last=head;
  	while(last->next!=NULL)
  	{
  		last=last->next;
	  }
  	last->next=p;
  	return head;
  }
  
  Node *list_pop_front(Node*head)
  {
  	Node*p=head->next;
  	free(head);
  	return p;
  }
  
  int list_len(Node*head)
  {
  	int count=0;
	  while(head!=NULL)
	  {
		count++;
		head=head->next;
	   } 
	   return count;
  }
  
  
 Node* list_find(Node*head,int v)
  {
  	Node*p=head;
  	while(p!=NULL&&p->data!=v )
  	{
  		p=p->next;
	  }
	  return p;
  }
  
  Node*list_delete(struct Node*head,int v)
  {
  	Node*prev=NULL;
  	Node*cur= head;
  	while(cur!=NULL &&cur->data!=v)
  	{
  		prev=cur;
  		cur=cur->next;
  		
	  }
	  if(cur==NULL) return head;
	  
	  if(prev==NULL) head=cur->next;
	  else 
	  prev->next=cur->next;
	  free(cur);
	  return head;
  }
  
  
  
  void list_print(const Node *head)
  {
  	const Node*p=head;
  	while(p!=NULL)
  	{
  		printf("%d ",p->data);
  		p=p->next; 
	  }
	printf("\n");
	  
  }
  
  
  void list_free(Node*head)
  {
  	while(head!=NULL)
  	{
  	Node*next=head->next;
  free(head);
  head=next;
  	
  		
	  }
 
  
  }
  

/* ===================== 栈 6 个（填空，把 0 改成正确的写法） ===================== */
/* 规则：top 表示"下一个空位的下标"，初始 0 */

void stack_init(Stack *s)
{
    s->top = 0;
}

int stack_empty(Stack *s)
{
    return (s->top == 0);          /* 空 = 一个都没放 */
}

int stack_full(Stack *s)
{
    return (s->top == STACK_CAP);  /* 满 = 100 格都写了 */
}

int stack_push(Stack *s, int v)
{
	if(stack_full(s)) return 0;
	s->data[s->top]=v;
	s->top++;
	return 1;
}
int stack_pop (Stack *s, int *out)
{
	if(stack_empty(s)) return 0;
	s->top--;
	*out=s->data[s->top];
	return 1;
}
int stack_peek(Stack *s, int *out)
{
	if(stack_empty(s)) return 0;
	*out=s->data[s->top-1];
	return 1;
	
}


/* ===================== 队列 5 个（填空） ===================== */
/* 规则：head 是下一个要取的位置，tail 是下一个要写的位置，都从 0 开始 */

void queue_init(Queue *q)
{
    q->head = 0;
    q->tail = 0;
}

int queue_empty(Queue *q)
{
    return (q->head == q->tail);                 /* 两者相等就是空 */
}

int queue_full(Queue *q)
{
    return ((q->tail + 1) % QUEUE_CAP == q->head); /* 留一格区分空和满 */
}

int queue_push(Queue *q, int v)
{
    if (queue_full(q)) return 0;
    q->data[q->tail] = v;                              /* TODO⑥ 写进哪一格？ */
    q->tail = (q->tail + 1) % QUEUE_CAP;
    return 1;
}

int queue_pop(Queue *q, int *out)
{
    if (queue_empty(q)) return 0;
    *out = q->data[q->head];                           /* TODO⑦ 从哪一格取？ */
    q->head = (q->head + 1) % QUEUE_CAP;
    return 1;
}
