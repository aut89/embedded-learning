#include<stdio.h>
struct Stack{
	int data[100];
	int top;
};

// 初始化栈：top=0，top代表下一个要存放的位置
void init(struct Stack*s)
{
	s->top = 0;
}

// 判断栈空：空返回1，否则0
int isEmpty(struct Stack*s)
{
	return s->top == 0;
}

// 判断栈满：满返回1，否则0
int isFull(struct Stack*s){
	return s->top >= 100;
}

// 入栈：成功返回1，栈满失败返回0
int push(struct Stack*s,int v)
{
	if(isFull(s))
		return 0;
	s->data[s->top] = v;
	s->top++;
	return 1;
}

// 出栈：返回栈顶值；栈空返回-1（有局限，后面说）
int pop(struct Stack*s)
{
	if(isEmpty(s))
		return -1;
	s->top--;
	return s->data[s->top];
}

// 取栈顶（查看，不弹出）
int peek(struct Stack*s)
{
	if(isEmpty(s))
		return -1;
	return s->data[s->top - 1];
}

int main (void)
{
	struct Stack s;
	init(&s);
	push(&s, 1);
    push(&s, 2);
    push(&s, 3);

    printf("%d ", pop(&s));
    printf("%d ", pop(&s));
    printf("%d\n", pop(&s));
    return 0;
 }

