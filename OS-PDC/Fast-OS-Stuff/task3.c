#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct Task {
    int data;
} Task;

typedef struct Queue {
    Task* tasks[10];
    int front, rear;
} Queue;

pthread_mutex_t queue_lock;
Queue task_queue;

int queue_empty(Queue* queue) {
    return queue->front == queue->rear;
}

Task* dequeue(Queue* queue) {
    if (queue_empty(queue)) return NULL;
    Task* task = queue->tasks[queue->front];
    queue->front = (queue->front + 1) % 10;
    return task;
}

int validate(Task* task) {
    if (task->data < 0) {
        return -1;
    }
    return 0;
}

void process(Task* task) {
    printf("Processing task with data: %d\n", task->data);
    free(task);
}

void* worker(void* arg) {
    Task* task = malloc(sizeof(Task));
    pthread_cleanup_push(free, task);

    while (1) {
        pthread_mutex_lock(&queue_lock);

        if (queue_empty(&task_queue)) {
            pthread_mutex_unlock(&queue_lock);
            continue;
        }

        task = dequeue(&task_queue);
        pthread_mutex_unlock(&queue_lock);

        if (validate(task) == -1) {
            pthread_cancel(pthread_self());
        }

        process(task);
    }

    pthread_cleanup_pop(1);
    return NULL;
}

int main() {
    pthread_mutex_init(&queue_lock, NULL);
    task_queue.front = task_queue.rear = 0;

    pthread_t workers[5];
    for (int i = 0; i < 5; i++) {
        pthread_create(&workers[i], NULL, worker, NULL);
    }

    for (int i = 0; i < 10; i++) {
        Task* new_task = malloc(sizeof(Task));
        new_task->data = (i % 2 == 0) ? i : -1; 
        pthread_mutex_lock(&queue_lock);
        task_queue.tasks[task_queue.rear] = new_task;
        task_queue.rear = (task_queue.rear + 1) % 10;
        pthread_mutex_unlock(&queue_lock);
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(workers[i], NULL);
    }

    pthread_mutex_destroy(&queue_lock);
    return 0;
}