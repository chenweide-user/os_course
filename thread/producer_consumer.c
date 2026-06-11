#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5      // 缓冲区大小
#define PRODUCERS 2        // 生产者线程数
#define CONSUMERS 2        // 消费者线程数
#define PRODUCTS_PER_P 5   // 每个生产者生产的产品数

int buffer[BUFFER_SIZE];   // 循环缓冲区
int in = 0, out = 0;       // 写入位置和读取位置

sem_t empty;               // 空闲位置计数
sem_t full;                // 已占位置计数
pthread_mutex_t mutex;     // 保护缓冲区访问

void* producer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < PRODUCTS_PER_P; i++) {
        int product = id * 100 + i;  // 随便生成一个产品编号
        sem_wait(&empty);            // 等待有空位
        pthread_mutex_lock(&mutex);  // 进入临界区

        // 放入缓冲区
        buffer[in] = product;
        printf("生产者 %d 生产了 %d，放入位置 %d\n", id, product, in);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&full);             // 产品数+1，唤醒消费者

        usleep(rand() % 200000);     // 模拟生产耗时
    }
    printf("生产者 %d 结束生产\n", id);
    return NULL;
}

void* consumer(void* arg) {
    int id = *(int*)arg;
    int total_consumed = 0;
    // 消费者持续运行直到所有产品都被消费（总共 PRODUCTS_PER_P * PRODUCERS 个产品）
    while (1) {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        if (total_consumed >= PRODUCERS * PRODUCTS_PER_P) {
            // 已经没有更多产品，但上面 sem_wait 可能多等了，需要释放信号量并退出
            pthread_mutex_unlock(&mutex);
            sem_post(&full);   // 因为实际上没有产品可拿，归还 full 计数
            break;
        }

        int product = buffer[out];
        printf("消费者 %d 消费了 %d，取自位置 %d\n", id, product, out);
        out = (out + 1) % BUFFER_SIZE;
        total_consumed++;

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);              // 空位+1，唤醒生产者

        usleep(rand() % 300000);       // 模拟消费耗时
    }
    printf("消费者 %d 结束消费\n", id);
    return NULL;
}

int main() {
    srand(time(NULL));

    // 初始化信号量和互斥锁
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    pthread_t prods[PRODUCERS], cons[CONSUMERS];
    int prod_ids[PRODUCERS], cons_ids[CONSUMERS];

    // 创建生产者线程
    for (int i = 0; i < PRODUCERS; i++) {
        prod_ids[i] = i + 1;
        pthread_create(&prods[i], NULL, producer, &prod_ids[i]);
    }
    // 创建消费者线程
    for (int i = 0; i < CONSUMERS; i++) {
        cons_ids[i] = i + 1;
        pthread_create(&cons[i], NULL, consumer, &cons_ids[i]);
    }

    // 等待所有线程结束
    for (int i = 0; i < PRODUCERS; i++) {
        pthread_join(prods[i], NULL);
    }
    for (int i = 0; i < CONSUMERS; i++) {
        pthread_join(cons[i], NULL);
    }

    // 销毁同步对象
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    printf("所有产品生产并消费完毕！\n");
    return 0;
}