#include <stdio.h>
#include <string.h>

struct Student {
    char name[16];
    int  score;
};

/* 1. 打印全部：用指针遍历，不要用 arr[i] */
void print_all(struct Student *arr, int n) {
    /* 你写 */
    struct Student*p=arr;
 for( p=arr;p<arr+n;p++)
 {
 	 printf("%s %d\n", p->name, p->score);    // p 是地址，用 -> 取成员
 }
}

/* 2. 按分数从高到低排序：冒泡，用指针 */

    /* 你写 */
void sort_by_score(struct Student *arr, int n) {
	int i,j;
    for ( i = 0; i < n - 1; i++) {          // 第 1 步：比 n-1 轮
        for ( j = 0; j < n - 1 - i; j++) {  // 第 2 步：相邻两个比
            if (arr[j].score<arr[j+1].score) {
            	struct Student tmp=arr[j];
				arr[j]=arr[j+1];
				arr[j+1]=tmp; 
			        // 第 3 步：什么时候换？
                // 交换整个结构体，三行
            }
        }
    }
}

/* 3. 返回分数最高的那个学生的指针 */
struct Student *find_max(struct Student *arr, int n) {
    struct Student *best = arr;
    struct Student *p = arr + 1;   // 这里是指针 *p
    for (; p < arr + n; p++) {
        if (p->score > best->score) {
            best = p;
        }
    }
    return best;
}

int main(void) {
    struct Student s[4] = {
        {"张三", 78},
        {"李四", 92},
        {"王五", 65},
        {"赵六", 88},
    };
    int n = 4;

    printf("sizeof(struct Student) = %d\n", (int)sizeof(struct Student));  // 先猜：20? 24?

    printf("--- 排序前 ---\n");
    print_all(s, n);

    sort_by_score(s, n);

    printf("--- 排序后 ---\n");
    print_all(s, n);

    struct Student *best = find_max(s, n);
    printf("最高分: %s %d\n", best->name, best->score);

    return 0;
}
