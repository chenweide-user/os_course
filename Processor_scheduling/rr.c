#include <stdio.h>

#define MAX 100

typedef struct {
    int id;
    int arrive;
    int burst;
    int remaining;
    int finish;
    int turnaround;
} Process;

typedef struct {
    int data[MAX];
    int front, rear;
} Queue;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isEmpty(Queue *q) {
    return q->front > q->rear;
}

void enqueue(Queue *q, int val) {
    q->data[++(q->rear)] = val;
}

int dequeue(Queue *q) {
    return q->data[(q->front)++];
}

int main() {
    int n, quantum;
    Process p[MAX];
    int inQueue[MAX] = {0};  // 标记进程是否已在就绪队列中
    Queue ready;
    initQueue(&ready);

    printf("请输入进程数量: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("进程 P%d 的到达时间 运行时间: ", i + 1);
        scanf("%d %d", &p[i].arrive, &p[i].burst);
        p[i].remaining = p[i].burst;
        p[i].finish = 0;
    }
    printf("请输入时间片大小: ");
    scanf("%d", &quantum);

    int current_time = 0;
    int completed = 0;
    float total_turnaround = 0;

    printf("\nRR调度顺序（时间片=%d）：\n", quantum);

    // 初始将所有到达时间为0的进程加入队列
    for (int i = 0; i < n; i++) {
        if (p[i].arrive <= current_time && p[i].remaining > 0 && !inQueue[i]) {
            enqueue(&ready, i);
            inQueue[i] = 1;
        }
    }

    while (completed < n) {
        if (isEmpty(&ready)) {
            // 没有就绪进程，时间跳到下一个到达时间
            int next_arrival = 999999;
            for (int i = 0; i < n; i++) {
                if (p[i].remaining > 0 && p[i].arrive < next_arrival) {
                    next_arrival = p[i].arrive;
                }
            }
            current_time = next_arrival;
            // 将所有到达时间 <= current_time 且未完成的进程加入队列
            for (int i = 0; i < n; i++) {
                if (p[i].remaining > 0 && p[i].arrive <= current_time && !inQueue[i]) {
                    enqueue(&ready, i);
                    inQueue[i] = 1;
                }
            }
            continue;
        }

        int idx = dequeue(&ready);
        inQueue[idx] = 0;  // 移出队列标记

        // 计算本次运行的时间片长度
        int run_time = (p[idx].remaining < quantum) ? p[idx].remaining : quantum;
        int start_time = current_time;
        current_time += run_time;
        p[idx].remaining -= run_time;

        printf("P%d: [%d, %d)\n", p[idx].id, start_time, current_time);

        // 检查在本次运行期间是否有新进程到达（到达时间在 (start_time, current_time] 内）
        for (int i = 0; i < n; i++) {
            if (p[i].remaining > 0 && !inQueue[i] && p[i].arrive > start_time && p[i].arrive <= current_time) {
                enqueue(&ready, i);
                inQueue[i] = 1;
            }
        }

        if (p[idx].remaining == 0) {
            // 进程完成
            p[idx].finish = current_time;
            p[idx].turnaround = p[idx].finish - p[idx].arrive;
            total_turnaround += p[idx].turnaround;
            completed++;
            printf("  -> P%d 完成，周转时间: %d\n", p[idx].id, p[idx].turnaround);
        } else {
            // 未完成，放回队尾
            enqueue(&ready, idx);
            inQueue[idx] = 1;
        }
    }

    printf("\n平均周转时间: %.2f\n", total_turnaround / n);
    return 0;
}