#include <stdio.h>
#include <limits.h>  // 用于 INT_MAX

typedef struct {
    int id;          // 进程ID
    int arrive;      // 到达时间
    int burst;       // 运行时间
    int start;       // 开始时间
    int finish;      // 完成时间
    int turnaround;  // 周转时间
    int completed;   // 是否已完成（0未完成，1已完成）
} Process;

int main() {
    int n;
    printf("请输入进程数量: ");
    scanf("%d", &n);

    Process p[n];
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("进程 P%d 的到达时间 运行时间: ", i + 1);
        scanf("%d %d", &p[i].arrive, &p[i].burst);
        p[i].completed = 0;   // 初始未完成
    }

    int current_time = 0;
    int completed_count = 0;
    float total_turnaround = 0;

    printf("\nSJF（非抢占）调度顺序：\n");

    while (completed_count < n) {
        // 找出当前已到达且未完成的进程中，运行时间最短的
        int shortest_index = -1;
        int min_burst = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!p[i].completed && p[i].arrive <= current_time) {
                if (p[i].burst < min_burst) {
                    min_burst = p[i].burst;
                    shortest_index = i;
                }
            }
        }

        if (shortest_index == -1) {
            // 当前没有进程到达，时间直接跳到下一个到达时间
            int next_arrival = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (!p[i].completed && p[i].arrive < next_arrival) {
                    next_arrival = p[i].arrive;
                }
            }
            current_time = next_arrival;
            continue;
        }

        // 运行选中的进程
        int idx = shortest_index;
        p[idx].start = current_time;
        p[idx].finish = p[idx].start + p[idx].burst;
        p[idx].turnaround = p[idx].finish - p[idx].arrive;
        total_turnaround += p[idx].turnaround;
        current_time = p[idx].finish;
        p[idx].completed = 1;
        completed_count++;

        printf("P%d -> 开始:%d 完成:%d 周转:%d\n",
               p[idx].id, p[idx].start, p[idx].finish, p[idx].turnaround);
    }

    printf("\n平均周转时间: %.2f\n", total_turnaround / n);

    return 0;
}