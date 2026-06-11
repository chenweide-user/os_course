#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define READERS_NUM 5      // 读者线程数
#define WRITERS_NUM 2      // 写者线程数
#define READ_COUNT_MAX 3   // 每个读者读的次数
#define WRITE_COUNT_MAX 3  // 每个写者写的次数

int shared_data = 0;       // 共享数据
int read_count = 0;        // 当前读者数量

sem_t wrt;                 // 写者互斥信号量（也用于第一个读者阻止写者）
pthread_mutex_t mutex;     // 保护 read_count

void* reader(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < READ_COUNT_MAX; i++) {
        // 读者进入
        pthread_mutex_lock(&mutex);
        read_count++;
        if (read_count == 1) {
            sem_wait(&wrt);   // 第一个读者阻止写者
        }
        pthread_mutex_unlock(&mutex);

        // 读操作（临界区）
        printf("读者 %d 读取数据: %d\n", id, shared_data);
        usleep(rand() % 200000);   // 模拟读取耗时

        // 读者离开
        pthread_mutex_lock(&mutex);
        read_count--;
        if (read_count == 0) {
            sem_post(&wrt);   // 最后一个读者唤醒写者
        }
        pthread_mutex_unlock(&mutex);

        usleep(rand() % 100000);   // 模拟间隔
    }
    printf("读者 %d 完成\n", id);
    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < WRITE_COUNT_MAX; i++) {
        sem_wait(&wrt);      // 写者互斥（阻塞其他写者和读者）
        // 写操作
        shared_data++;
        printf("写者 %d 写入数据: %d\n", id, shared_data);
        usleep(rand() % 300000);   // 模拟写入耗时
        sem_post(&wrt);

        usleep(rand() % 150000);
    }
    printf("写者 %d 完成\n", id);
    return NULL;
}

int main() {
    srand(time(NULL));

    // 初始化信号量和互斥锁
    sem_init(&wrt, 0, 1);
    pthread_mutex_init(&mutex, NULL);

    pthread_t readers[READERS_NUM], writers[WRITERS_NUM];
    int reader_ids[READERS_NUM], writer_ids[WRITERS_NUM];

    // 创建读者线程
    for (int i = 0; i < READERS_NUM; i++) {
        reader_ids[i] = i + 1;
        pthread_create(&readers[i], NULL, reader, &reader_ids[i]);
    }
    // 创建写者线程
    for (int i = 0; i < WRITERS_NUM; i++) {
        writer_ids[i] = i + 1;
        pthread_create(&writers[i], NULL, writer, &writer_ids[i]);
    }

    // 等待所有线程结束
    for (int i = 0; i < READERS_NUM; i++) {
        pthread_join(readers[i], NULL);
    }
    for (int i = 0; i < WRITERS_NUM; i++) {
        pthread_join(writers[i], NULL);
    }

    // 销毁同步对象
    sem_destroy(&wrt);
    pthread_mutex_destroy(&mutex);

    printf("所有读者写者完成，最终数据: %d\n", shared_data);
    return 0;
}