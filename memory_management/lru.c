#include <stdio.h>
#include <stdbool.h>

#define MAX_REFERENCES 100
#define MAX_FRAMES 10

int main() {
    int ref[MAX_REFERENCES];
    int frames[MAX_FRAMES];
    int last_used[MAX_FRAMES]; // 记录每个物理块中页面最后一次使用的时间戳（访问序号）
    int ref_len, frame_num;
    int page_faults = 0;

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

    // 初始化物理块和最后使用时间
    for (int i = 0; i < frame_num; i++) {
        frames[i] = -1;
        last_used[i] = -1;
    }

    printf("\nLRU页面置换算法模拟\n");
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
                last_used[j] = i;   // 更新该页面的使用时间
                break;
            }
        }

        // 输出步骤和访问页
        printf("%d\t%d\t", i + 1, page);

        if (found) {
            // 命中，无缺页
            printf("命中\t\t");
        } else {
            // 缺页
            page_faults++;

            // 找一个空闲块或根据 LRU 淘汰
            int replace_index = -1;
            // 先找是否有空闲块
            for (int j = 0; j < frame_num; j++) {
                if (frames[j] == -1) {
                    replace_index = j;
                    break;
                }
            }
            if (replace_index == -1) {
                // 无空闲块，找出最近最久未使用的页面（last_used 最小）
                int min_time = i; // i 是当前时间，初始设一个较大值
                for (int j = 0; j < frame_num; j++) {
                    if (last_used[j] < min_time) {
                        min_time = last_used[j];
                        replace_index = j;
                    }
                }
                printf("置换%d\t\t", frames[replace_index]);
            } else {
                printf("装入\t\t");
            }
            // 执行置换/装入
            frames[replace_index] = page;
            last_used[replace_index] = i;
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

        if (!found)
            printf("缺页\n");
        else
            printf("命中\n");
    }

    printf("\n缺页次数: %d\n", page_faults);
    printf("缺页率: %.2f%%\n", (float)page_faults / ref_len * 100);

    return 0;
}