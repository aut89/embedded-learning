#include <stdio.h>
#include <stdlib.h>
#include "ds.h"

/* ============================================================
 * 链表
 * ============================================================ */

Node *list_push_front(Node *head, int v)
{
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) return head;

    p->data = v;
    p->next = head;
    return p;
}

Node *list_push_back(Node *head, int v)
{
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) return head;

    p->data = v;
    p->next = NULL;

    if (head == NULL) return p;

    Node *last = head;
    while (last->next != NULL) last = last->next;
    last->next = p;
    return head;
}

Node *list_pop_front(Node *head)
{
    if (head == NULL) return NULL;

    Node *next = head->next;   /* 先记住 */
    free(head);                /* 再释放 */
    return next;
}

Node *list_find(Node *head, int v)
{
    Node *p = head;
    while (p != NULL) {
        if (p->data == v) return p;
        p = p->next;
    }
    return NULL;
}

Node *list_delete(Node *head, int v)
{
    if (head == NULL) return NULL;
    if (head->data == v) return list_pop_front(head);

    Node *prev = head;
    Node *cur  = head->next;

    while (cur != NULL) {
        if (cur->data == v) {
            prev->next = cur->next;   /* 先接上 */
            free(cur);                /* 再拆掉 */
            return head;
        }
        prev = cur;
        cur  = cur->next;
    }
    return head;
}

int list_len(Node *head)
{
    int n = 0;
    while (head != NULL) {
        n++;
        head = head->next;
    }
    return n;
}

void list_print(const Node *head)
{
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

void list_free(Node *head)
{
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

/* ============================================================
 * 栈
 * ============================================================ */

void stack_init(Stack *s)      { s->top = 0; }
int  stack_empty(Stack *s)     { return s->top == 0; }
int  stack_full(Stack *s)      { return s->top >= STACK_CAP; }

int stack_push(Stack *s, int v)
{
    if (stack_full(s)) return 0;
    s->data[s->top] = v;
    s->top++;
    return 1;
}

int stack_pop(Stack *s, int *out)
{
    if (stack_empty(s)) return 0;
    s->top--;
    *out = s->data[s->top];
    return 1;
}

int stack_peek(Stack *s, int *out)
{
    if (stack_empty(s)) return 0;
    *out = s->data[s->top - 1];   /* 不动 top */
    return 1;
}

/* ============================================================
 * 环形队列
 * ============================================================ */

void queue_init(Queue *q)
{
    q->head = 0;
    q->tail = 0;
}

int queue_empty(Queue *q)
{
    return q->head == q->tail;
}

int queue_full(Queue *q)
{
    return (q->tail + 1) % QUEUE_CAP == q->head;
}

/* ------------------------------------------------------------
 * TODO（第 31 天你来填）：下面两个函数的函数体
 *
 * queue_push 要做三件事：
 *   ① 满了就 return 0
 *   ② 把 v 放进 q->data[q->tail]
 *   ③ 让 q->tail 前进一格并且绕回 0 —— 用取模
 *
 * queue_pop 要做三件事：
 *   ① 空了就 return 0
 *   ② 把 q->data[q->head] 通过 *out 交出去
 *   ③ 让 q->head 前进一格并且绕回 0 —— 用取模
 *
 * 填完把这两个 return 0 删掉。
 * ------------------------------------------------------------ */


int queue_push(Queue *q, int v)
{
   if(queue_full(q))  return 0;            // ① 满了
      q->data[q->tail]=v;                  // ② 放进去
     q->tail=(q->tail+1)%QUEUE_CAP;   // ③ 前进并绕回
    return 1;
}

int queue_pop(Queue *q, int *out)
{
    if (queue_empty(q)) return 0;             // ① 空了
    *out = q->data[q->head];                  // ② 交出去
    q->head = (q->head + 1) % QUEUE_CAP;      // ③ 前进并绕回
    return 1;
}
