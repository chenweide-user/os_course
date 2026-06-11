#include <stdio.h>
#include <stdbool.h>

#define MAX_REFERENCES 100   // 最大访问序列长度
#define MAX_FRAMES 10         // 最大物理块数

int main() {
    int ref[MAX_REFERENCES];
    int frames[MAX_FRAMES];
    int ref_len, frame_num;
    int page_faults = 0;
    int pointer = 0;   // FIFO队列指针，指向下一个将被替换的位置

    // 输入页面访问序列
    printf("请输入页面访问序列长度: ");
    scanf("%d", &ref_len);
    printf("请输入页面访问序列（空格分隔）: ");
    for (int i = 0; i < ref_len; i++) {
        scanf("%d", &ref[i]);
    }

    // 输入物理块数
    printf("请输入物理块数: ");
    scanf("%d", &frame_num);

    // 初始化物理块为 -1（表示空闲）
    for (int i = 0; i < frame_num; i++) {
        frames[i] = -1;
    }

    printf("\nFIFO页面置换算法模拟\n");
    printf("访问序列: ");
    for (int i = 0; i < ref_len; i++) printf("%d ", ref[i]);
    printf("\n物理块数: %d\n\n", frame_num);
    printf("步骤\t访问页\t物理块状态\t\t缺页?\n");

    // 模拟页面访问
    for (int i = 0; i < ref_len; i++) {
        int page = ref[i];
        bool found = false;

        // 检查页面是否已在物理块中
        for (int j = 0; j < frame_num; j++) {
            if (frames[j] == page) {
                found = true;
                break;
            }
        }

        // 输出步骤信息
        printf("%d\t%d\t", i + 1, page);

        if (found) {
            // 命中，无缺页
            printf("命中\t\t");
        } else {
            // 缺页
            page_faults++;
            // 如果所有物理块都已被占用，则进行FIFO置换
            if (frames[pointer] != -1) {
                printf("置换%d\t\t", frames[pointer]);
            } else {
                printf("装入\t\t");
            }
            frames[pointer] = page;
            pointer = (pointer + 1) % frame_num;
        }

        // 输出当前物理块状态
        printf("[");
        for (int j = 0; j < frame_num; j++) {
            if (frames[j] != -1)
                printf(" %d", frames[j]);
            else
                printf(" -");
        }
        printf(" ]\t");

        if (!found) {
            printf("缺页");
        } else {
            printf("命中");
        }
        printf("\n");
    }

    // 输出统计结果
    printf("\n缺页次数: %d\n", page_faults);
    printf("缺页率: %.2f%%\n", (float)page_faults / ref_len * 100);

    return 0;
}