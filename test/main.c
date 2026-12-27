#include <stdio.h>
#include "ds.h"

/* ------------------------------------------------------------
 * 极简测试框架：失败就记一笔并打印行号，最后统一报数
 * ------------------------------------------------------------ */
static int g_fail = 0;

#define CHECK(cond)                                                  \
    do {                                                             \
        if (!(cond)) {                                               \
            printf("  FAIL  line %d : %s\n", __LINE__, #cond);       \
            g_fail++;                                                \
        }                                                            \
    } while (0)

/* ---------------- 链表 ---------------- */
static void test_list(void)
{
    Node *h = NULL;
    int before = g_fail;

    h = list_push_back(h, 5);
    h = list_push_back(h, 4);
    h = list_push_back(h, 3);
    h = list_push_back(h, 2);
    h = list_push_back(h, 1);

    printf("list  : ");
    list_print(h);
    CHECK(list_len(h) == 5);

    h = list_delete(h, 3);              /* 删中间 */
    CHECK(list_len(h) == 4);
    CHECK(list_find(h, 3) == NULL);
    CHECK(list_find(h, 2) != NULL);

    h = list_delete(h, 9);              /* 删不存在的，应无变化 */
    CHECK(list_len(h) == 4);

    h = list_delete(h, 5);              /* 删头 */
    CHECK(list_len(h) == 3);
    CHECK(h->data == 4);

    list_free(h);
    printf("        %s\n", g_fail == before ? "OK" : "FAILED");
}

/* ---------------- 栈 ---------------- */
static void test_stack(void)
{
    Stack s;
    int v = 0;
    int before = g_fail;

    stack_init(&s);
    CHECK(stack_empty(&s));

    CHECK(stack_push(&s, 1) == 1);
    CHECK(stack_push(&s, 2) == 1);
    CHECK(stack_push(&s, 3) == 1);

    CHECK(stack_peek(&s, &v) == 1);
    CHECK(v == 3);                      /* peek 不该改变栈 */

    CHECK(stack_pop(&s, &v) == 1 && v == 3);
    CHECK(stack_pop(&s, &v) == 1 && v == 2);
    CHECK(stack_pop(&s, &v) == 1 && v == 1);

    CHECK(stack_pop(&s, &v) == 0);      /* 空栈取不出 */
    CHECK(stack_empty(&s));

    printf("stack : %s\n", g_fail == before ? "3 2 1 OK" : "FAILED");
}

/* ---------------- 环形队列 ---------------- */
static void test_queue(void)
{
    Queue q;
    int v = 0;
    int i;
    int ok = 1;
    int before = g_fail;

    queue_init(&q);
    CHECK(queue_empty(&q));

    /* 8 格的环最多放 7 个（留一格区分空和满） */
    for (i = 1; i <= 7; i++)
        if (queue_push(&q, i) != 1) ok = 0;
    CHECK(ok);

    CHECK(queue_full(&q));
    CHECK(queue_push(&q, 99) == 0);     /* 满了放不进 */

    ok = 1;
    for (i = 1; i <= 7; i++) {          /* 先进先出 */
        if (queue_pop(&q, &v) != 1 || v != i) ok = 0;
    }
    CHECK(ok);

    CHECK(queue_pop(&q, &v) == 0);      /* 空队列取不出 */

    /* 关键：反复进出 20 次，必须能绕回 */
    ok = 1;
    for (i = 1; i <= 20; i++) {
        if (queue_push(&q, i) != 1) { ok = 0; break; }
        if (queue_pop(&q, &v) != 1 || v != i) { ok = 0; break; }
    }
    CHECK(ok);

    printf("queue : %s\n", g_fail == before ? "1..7 进出 + 绕回 OK" : "FAILED");
}

int main(void)
{
    test_list();
    test_stack();
    test_queue();

    if (g_fail == 0) {
        printf("\nALL PASS\n");
        return 0;
    }
    printf("\n%d 项失败\n", g_fail);
    return 1;
}
