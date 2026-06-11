#include <stdio.h>

// 进程结构体
typedef struct {
    int id;          // 进程ID（自动生成）
    int arrive;      // 到达时间
    int burst;       // 运行时间
    int start;       // 开始时间
    int finish;      // 完成时间
    int turnaround;  // 周转时间
} Process;

int main() {
    int n;
    printf("请输入进程数量: ");
    scanf("%d", &n);

    Process p[n];  // 动态数组（C99 支持）

    // 动态输入每个进程的参数
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("进程 P%d 的到达时间 运行时间: ", i + 1);
        scanf("%d %d", &p[i].arrive, &p[i].burst);
    }

    // 按到达时间排序（FCFS 顺序）—— 冒泡排序
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].arrive > p[j + 1].arrive) {
                Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

    int current_time = 0;
    float total_turnaround = 0;

    printf("\nFCFS 调度顺序：\n");

    for (int i = 0; i < n; i++) {
        // 如果当前时间小于进程到达时间，则等待
        if (current_time < p[i].arrive) {
            current_time = p[i].arrive;
        }
        p[i].start = current_time;
        p[i].finish = p[i].start + p[i].burst;
        p[i].turnaround = p[i].finish - p[i].arrive;
        total_turnaround += p[i].turnaround;
        current_time = p[i].finish;

        printf("P%d -> 开始:%d 完成:%d 周转:%d\n",
               p[i].id, p[i].start, p[i].finish, p[i].turnaround);
    }

    printf("\n平均周转时间: %.2f\n", total_turnaround / n);

    return 0;
}