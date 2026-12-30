# 嵌入式 C 数据结构库

用纯 C99 手写的链表、栈、环形队列，**无第三方依赖**，`gcc` 一行命令编译。

## 编译

```bash
gcc -std=c99 -Wall -Iinclude src/ds.c test/main.c -o test/test.exe
./test/test.exe
```

## 期望输出

```
list  : 5 4 3 2 1
        OK
stack : 3 2 1 OK
queue : 1..7 进出 + 绕回 OK

ALL PASS
```

## 目录

```
include/ds.h    所有类型定义与函数声明
src/ds.c        实现
test/main.c     测试用例（51 项断言）
```

## 提供的能力

| 结构    | 接口                                                                                                   |
| ----- | ---------------------------------------------------------------------------------------------------- |
| 单向链表  | `list_push_front` `list_push_back` `list_pop_front` `list_find` `list_delete` `list_len` `list_free` |
| 栈（数组） | `stack_init` `stack_push` `stack_pop` `stack_peek` `stack_empty` `stack_full`                        |
| 环形队列  | `queue_init` `queue_push` `queue_pop` `queue_empty` `queue_full`                                     |

## 测试

51 项断言，覆盖链表、栈、队列的边界（空表 pop、满队列 push、删除不存在的值、环形绕回）。
跑 `test\test.exe`，最后一行必须是 `ALL PASS`。

**已验证测试有效性**：故意注释掉 `queue_pop` 里的 `q->head = (q->head + 1) % QUEUE_CAP;`，重新编译后测试立刻报 **3 处 FAIL**（`queue : FAILED`）；恢复这行后重新编译，回到 `ALL PASS`。

## 踩过的坑

> 每条格式：**现象 → 原因 → 怎么发现的**。把下面 `______` 填掉。

### 1. realloc 之后原指针丢了

- **现象**：扩容后程序崩溃，报 `invalid pointer`
- **原因**：写成了 `head = realloc(head, ...)`。realloc 失败时返回 NULL，
  直接赋给 `head` 就把**原来的内存地址**覆盖掉了，原来那块内存再也找不回来（泄漏 + 崩溃）
- **正确写法**：先存进临时变量Node* tmp，判断非空后再赋给 head
- **怎么发现**：单步调试时看到 realloc 返回 `0x0`

### 2. 栈顶取错了位置

- **现象**：pop 出来的数比 push 进去的晚一个（或直接是乱码）
- **原因**：我的栈里 `top` 表示"**下一个空位**的下标"，不是"栈顶元素的下标"。
  所以取元素必须是**先减再用**：`data[--s->top]`。
  写成 `data[top--]` 会先取到那个还没放东西的 空格子里
- **正确写法**：`s->top--; *out = s->data[s->top];` 等价于 `*out = s->data[--s->top];`
- **怎么发现**：压 1、2、3 进去，pop 出来是 3、乱码、2

### 3. 链表先 free 再读 next

- **现象**：`free_list` 跑完直接崩溃，或释放到一半停住
- **原因**：写成 `free(head); head = head->next;`。
  `free(head)` 之后那块内存已经还给系统，`head->next` 已经是**垃圾值**（那块内存已归还系统），
  再去读它是未定义行为
- **正确写法**：先把 head->next 存进局部变量 `next`，再 `free(head)`，最后 `head = next`
- **怎么发现**：在 `free` 那行打断点，看 `head->next` 的值变成了乱码

## 说明

- 环形队列容量 8，实际可用 7 —— 留一格区分「空」和「满」
- 所有 `malloc` 失败都返回原链表头，不破坏已有数据
- 栈和队列的 `push` / `pop` 返回 `int`，用它表示成功与否，数据通过指针传出
