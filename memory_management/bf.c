#include <stdio.h>
#include <stdlib.h>

#define MAX_PARTITIONS 100

typedef struct {
    int start;      // 起始地址
    int size;       // 分区大小
    int pid;        // 占用进程的ID（-1表示空闲）
} Partition;

Partition parts[MAX_PARTITIONS];
int part_count = 0;

void init_memory(int total_size) {
    part_count = 1;
    parts[0].start = 0;
    parts[0].size = total_size;
    parts[0].pid = -1;
}

void show_memory() {
    printf("\n当前内存分区表：\n");
    printf("%-10s %-10s %-10s %s\n", "起始地址", "大小", "占用进程", "类型");
    for (int i = 0; i < part_count; i++) {
        printf("%-10d %-10d %-10d %s\n",
               parts[i].start, parts[i].size,
               parts[i].pid,
               parts[i].pid == -1 ? "空闲" : "已分配");
    }
}

void merge_free_partitions() {
    for (int i = 0; i < part_count - 1; i++) {
        if (parts[i].pid == -1 && parts[i+1].pid == -1) {
            parts[i].size += parts[i+1].size;
            for (int j = i+1; j < part_count - 1; j++)
                parts[j] = parts[j+1];
            part_count--;
            i--; // 重新检查合并后的位置
        }
    }
}

// 最佳适应分配
int allocate_best_fit(int pid, int size) {
    int best_idx = -1;
    int min_size = 0x7fffffff; // 初始最大整数

    // 1. 遍历所有空闲分区，找到大小足够且最小的分区
    for (int i = 0; i < part_count; i++) {
        if (parts[i].pid == -1 && parts[i].size >= size) {
            if (parts[i].size < min_size) {
                min_size = parts[i].size;
                best_idx = i;
            }
        }
    }

    if (best_idx == -1)
        return 0; // 分配失败

    int i = best_idx;
    if (parts[i].size == size) {
        // 完全占用
        parts[i].pid = pid;
    } else {
        // 分割：前半部分分配，后半部分空闲
        for (int j = part_count; j > i+1; j--)
            parts[j] = parts[j-1];
        part_count++;
        parts[i+1].start = parts[i].start + size;
        parts[i+1].size = parts[i].size - size;
        parts[i+1].pid = -1;
        parts[i].size = size;
        parts[i].pid = pid;
    }
    return 1;
}

int deallocate(int pid) {
    for (int i = 0; i < part_count; i++) {
        if (parts[i].pid == pid) {
            parts[i].pid = -1;
            merge_free_partitions();
            return 1;
        }
    }
    return 0;
}

int main() {
    int total_mem;
    printf("请输入内存总大小: ");
    scanf("%d", &total_mem);
    init_memory(total_mem);

    int op_count;
    printf("请输入操作次数: ");
    scanf("%d", &op_count);

    printf("\n操作格式: 类型 参数\n");
    printf("  分配: A 进程ID 大小\n");
    printf("  释放: D 进程ID\n\n");

    printf("%-4s %-10s %-10s %s\n", "步骤", "操作", "参数", "结果");

    for (int step = 1; step <= op_count; step++) {
        char type[2];
        scanf("%s", type);
        if (type[0] == 'A' || type[0] == 'a') {
            int pid, size;
            scanf("%d %d", &pid, &size);
            int ok = allocate_best_fit(pid, size);
            printf("%-4d %-10s %-10d %s\n", step, "分配", pid, ok ? "成功" : "失败（空间不足）");
        } else if (type[0] == 'D' || type[0] == 'd') {
            int pid;
            scanf("%d", &pid);
            int ok = deallocate(pid);
            printf("%-4d %-10s %-10d %s\n", step, "释放", pid, ok ? "成功" : "失败（进程不存在）");
        } else {
            printf("%-4d %-10s %-10s %s\n", step, "错误", "无效操作", "忽略");
            while(getchar() != '\n');
        }
    }

    show_memory();
    return 0;
}