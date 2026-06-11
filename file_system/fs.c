#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BLOCK_SIZE 64        // 每块大小 64 字节
#define BLOCK_COUNT 64       // 总共 64 块，总容量 4096 字节
#define MAX_FILES 10         // 最多支持 10 个文件
#define MAX_FILENAME 20      // 文件名最大长度

// 文件控制块（FCB）
typedef struct {
    char name[MAX_FILENAME];
    int start_block;         // 起始块号（连续分配）
    int block_num;           // 占用块数
    int size;                // 实际文件大小（字节）
    int valid;               // 1:有效文件, 0:空闲项
} FileEntry;

// 内存磁盘：模拟块存储
char disk[BLOCK_COUNT][BLOCK_SIZE];

// 空闲块位图（0表示空闲，1表示已用）
unsigned char bitmap[BLOCK_COUNT];

// 文件目录表
FileEntry file_table[MAX_FILES];

// 初始化：清空磁盘，位图全0，目录表清空
void init_fs() {
    memset(disk, 0, sizeof(disk));
    memset(bitmap, 0, sizeof(bitmap));
    for (int i = 0; i < MAX_FILES; i++) {
        file_table[i].valid = 0;
    }
}

// 显示位图（空闲块状态）
void show_bitmap() {
    printf("\n空闲块位图（0空闲 1占用）：\n");
    for (int i = 0; i < BLOCK_COUNT; i++) {
        printf("%d ", bitmap[i]);
        if ((i+1) % 16 == 0) printf("\n");
    }
    printf("\n");
}

// 查找空闲块（连续块分配，返回起始块号）
int allocate_blocks(int need_blocks) {
    int start = -1;
    int count = 0;
    for (int i = 0; i < BLOCK_COUNT; i++) {
        if (bitmap[i] == 0) {
            if (count == 0) start = i;
            count++;
            if (count == need_blocks) {
                // 标记这些块为占用
                for (int j = start; j < start + need_blocks; j++) {
                    bitmap[j] = 1;
                }
                return start;
            }
        } else {
            count = 0;
            start = -1;
        }
    }
    return -1; // 无足够连续空闲块
}

// 释放连续块
void free_blocks(int start_block, int block_num) {
    for (int i = start_block; i < start_block + block_num; i++) {
        bitmap[i] = 0;
    }
}

// 创建文件
int create_file(const char *name) {
    // 查找同名文件是否已存在
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].valid && strcmp(file_table[i].name, name) == 0) {
            printf("文件 %s 已存在，创建失败\n", name);
            return -1;
        }
    }
    // 寻找空闲目录项
    int idx = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_table[i].valid) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        printf("文件目录已满，创建失败\n");
        return -1;
    }
    // 创建只占目录，暂不分配块（写入时再分配）
    strcpy(file_table[idx].name, name);
    file_table[idx].start_block = -1;
    file_table[idx].block_num = 0;
    file_table[idx].size = 0;
    file_table[idx].valid = 1;
    printf("文件 %s 创建成功（目录项索引%d）\n", name, idx);
    return idx;
}

// 写入文件（覆盖写，需要重新分配连续空间）
int write_file(const char *name, const char *data) {
    int data_len = strlen(data);
    if (data_len == 0) return 0;
    int need_blocks = (data_len + BLOCK_SIZE - 1) / BLOCK_SIZE;
    // 查找文件
    int fidx = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].valid && strcmp(file_table[i].name, name) == 0) {
            fidx = i;
            break;
        }
    }
    if (fidx == -1) {
        printf("文件 %s 不存在\n", name);
        return -1;
    }
    // 如果已有块，先释放
    if (file_table[fidx].start_block != -1) {
        free_blocks(file_table[fidx].start_block, file_table[fidx].block_num);
        file_table[fidx].start_block = -1;
        file_table[fidx].block_num = 0;
    }
    // 分配新块
    int start = allocate_blocks(need_blocks);
    if (start == -1) {
        printf("空闲连续块不足，写入失败\n");
        return -1;
    }
    // 写入数据
    int offset = 0;
    for (int b = 0; b < need_blocks; b++) {
        int copy_len = (data_len - offset) > BLOCK_SIZE ? BLOCK_SIZE : (data_len - offset);
        memcpy(disk[start + b], data + offset, copy_len);
        offset += copy_len;
    }
    file_table[fidx].start_block = start;
    file_table[fidx].block_num = need_blocks;
    file_table[fidx].size = data_len;
    printf("文件 %s 写入成功，占 %d 块，起始块 %d\n", name, need_blocks, start);
    return 0;
}

// 读取文件
void read_file(const char *name) {
    int fidx = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].valid && strcmp(file_table[i].name, name) == 0) {
            fidx = i;
            break;
        }
    }
    if (fidx == -1) {
        printf("文件 %s 不存在\n", name);
        return;
    }
    if (file_table[fidx].start_block == -1) {
        printf("文件 %s 内容为空\n", name);
        return;
    }
    char buffer[BLOCK_COUNT * BLOCK_SIZE + 1] = {0};
    int offset = 0;
    for (int b = 0; b < file_table[fidx].block_num; b++) {
        memcpy(buffer + offset, disk[file_table[fidx].start_block + b], BLOCK_SIZE);
        offset += BLOCK_SIZE;
    }
    buffer[file_table[fidx].size] = '\0'; // 截断实际长度
    printf("文件 %s 内容：%s\n", name, buffer);
}

// 删除文件
int delete_file(const char *name) {
    int fidx = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].valid && strcmp(file_table[i].name, name) == 0) {
            fidx = i;
            break;
        }
    }
    if (fidx == -1) {
        printf("文件 %s 不存在\n", name);
        return -1;
    }
    if (file_table[fidx].start_block != -1) {
        free_blocks(file_table[fidx].start_block, file_table[fidx].block_num);
    }
    file_table[fidx].valid = 0;
    printf("文件 %s 已删除\n", name);
    return 0;
}

// 列出所有文件
void list_files() {
    printf("\n文件列表：\n");
    printf("%-20s %-8s %-8s %s\n", "文件名", "大小", "起始块", "块数");
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].valid) {
            printf("%-20s %-8d %-8d %d\n", 
                   file_table[i].name, 
                   file_table[i].size,
                   file_table[i].start_block,
                   file_table[i].block_num);
        }
    }
}

// 交互式命令行
void shell() {
    char cmd[32];
    char name[MAX_FILENAME];
    char data[BLOCK_COUNT * BLOCK_SIZE]; // 临时数据缓冲
    while (1) {
        printf("\n>>> ");
        scanf("%s", cmd);
        if (strcmp(cmd, "create") == 0) {
            scanf("%s", name);
            create_file(name);
        } else if (strcmp(cmd, "write") == 0) {
            scanf("%s", name);
            getchar(); // 吸收空格
            fgets(data, sizeof(data), stdin);
            data[strcspn(data, "\n")] = 0; // 去掉换行
            write_file(name, data);
        } else if (strcmp(cmd, "read") == 0) {
            scanf("%s", name);
            read_file(name);
        } else if (strcmp(cmd, "delete") == 0) {
            scanf("%s", name);
            delete_file(name);
        } else if (strcmp(cmd, "list") == 0) {
            list_files();
        } else if (strcmp(cmd, "bitmap") == 0) {
            show_bitmap();
        } else if (strcmp(cmd, "exit") == 0) {
            break;
        } else {
            printf("支持命令: create, write, read, delete, list, bitmap, exit\n");
        }
    }
}

int main() {
    init_fs();
    printf("简单文件系统模拟（连续分配，位图空闲管理）\n");
    printf("命令示例：\n");
    printf("  create test.txt\n");
    printf("  write test.txt Hello World\n");
    printf("  read test.txt\n");
    printf("  delete test.txt\n");
    printf("  list\n");
    printf("  bitmap\n");
    printf("  exit\n");
    shell();
    return 0;
}