#ifndef DS_H
#define DS_H

/* ============================================================
 * ds.h  —  嵌入式 C 手写数据结构库（头文件）
 * 只放声明，实现全在 src/ds.c
 * ============================================================ */

/* ---------------- 单向链表 ---------------- */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *list_push_front(Node *head, int v);
Node *list_push_back(Node *head, int v);
Node *list_pop_front(Node *head);
Node *list_find(Node *head, int v);
Node *list_delete(Node *head, int v);
int   list_len(Node *head);
void  list_print(const Node *head);
void  list_free(Node *head);

/* ---------------- 栈（数组实现）---------------- */
#define STACK_CAP 100

typedef struct Stack {
    int data[STACK_CAP];
    int top;                 /* 下一个空位的下标，同时也是元素个数 */
} Stack;

void stack_init(Stack *s);
int  stack_empty(Stack *s);
int  stack_full(Stack *s);
int  stack_push(Stack *s, int v);      /* 成功 1，满 0 */
int  stack_pop(Stack *s, int *out);    /* 成功 1，空 0 */
int  stack_peek(Stack *s, int *out);   /* 只看不取 */

/* ---------------- 环形队列 ---------------- */
#define QUEUE_CAP 8

typedef struct Queue {
    int data[QUEUE_CAP];
    int head;                /* 读位置：下一个要取的格子 */
    int tail;                /* 写位置：下一个要写的格子 */
} Queue;

void queue_init(Queue *q);
int  queue_empty(Queue *q);
int  queue_full(Queue *q);
int  queue_push(Queue *q, int v);
int  queue_pop(Queue *q, int *out);

#endif /* DS_H */
