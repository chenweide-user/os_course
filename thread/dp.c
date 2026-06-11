#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5               // 哲学家数量
#define THINK_TIME 1      // 思考时间（秒）
#define EAT_TIME 1        // 进餐时间（秒）

sem_t chopstick[N];       // 每根筷子的信号量（初值1）
sem_t room;               // 限制最多 N-1 人同时拿筷子（初值 N-1）

void* philosopher(void* arg) {
    int id = *(int*)arg;
    int left = id;                // 左筷子编号（假设 id 从 0 开始）
    int right = (id + 1) % N;     // 右筷子编号

    while (1) {
        // 思考
        printf("哲学家 %d 正在思考...\n", id);
        sleep(rand() % THINK_TIME + 1);

        // 准备进餐：先申请进入房间（限制人数）
        sem_wait(&room);

        // 拿起两根筷子（注意顺序可避免死锁，这里左右顺序固定，但因 room 限制，即使同时拿也没问题）
        sem_wait(&chopstick[left]);
        printf("哲学家 %d 拿起了左筷子 %d\n", id, left);
        sem_wait(&chopstick[right]);
        printf("哲学家 %d 拿起了右筷子 %d\n", id, right);

        // 进餐
        printf("哲学家 %d 正在进餐...\n", id);
        sleep(rand() % EAT_TIME + 1);

        // 放下筷子
        sem_post(&chopstick[left]);
        sem_post(&chopstick[right]);
        printf("哲学家 %d 放下了两根筷子\n", id);

        // 离开房间
        sem_post(&room);
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // 初始化信号量
    sem_init(&room, 0, N - 1);   // 最多 N-1 人同时拿筷子
    for (int i = 0; i < N; i++) {
        sem_init(&chopstick[i], 0, 1);
    }

    pthread_t philosophers[N];
    int ids[N];
    for (int i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&philosophers[i], NULL, philosopher, &ids[i]);
    }

    // 让程序运行一段时间（比如 30 秒）后自动结束，或按 Ctrl+C 终止
    sleep(30);
    printf("\n时间到，程序终止。\n");
    // 注意：这里没有清理线程，仅做演示。实际可增加结束标志让线程退出。

    // 销毁信号量（可选）
    for (int i = 0; i < N; i++) {
        sem_destroy(&chopstick[i]);
    }
    sem_destroy(&room);

    return 0;
}