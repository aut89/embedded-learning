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

| 结构 | 接口 |
|---|---|
| 单向链表 | `list_push_front` `list_push_back` `list_pop_front` `list_find` `list_delete` `list_len` `list_free` |
| 栈（数组） | `stack_init` `stack_push` `stack_pop` `stack_peek` `stack_empty` `stack_full` |
| 环形队列 | `queue_init` `queue_push` `queue_pop` `queue_empty` `queue_full` |

## 踩过的坑

1. （等你补：realloc 之后原指针那次）
2. （等你补：`data[top--]` 那次）
3. （等你补：链表先 free 再读 next 那次）

## 说明

- 环形队列容量 8，实际可用 7 —— 留一格区分「空」和「满」
- 所有 `malloc` 失败都返回原链表头，不破坏已有数据
- 栈和队列的 `push` / `pop` 返回 `int`，用它表示成功与否，数据通过指针传出
