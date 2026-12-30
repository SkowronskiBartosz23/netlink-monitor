#include "queue.h"

int q_init (queueStruct *q) {
    q->head = 0;
    q->tail = 0;
    q->count = 0;

    if (pthread_mutex_init(&q->mtx, NULL) != 0) {
        return -1;
    }

    if (pthread_cond_init(&q->notEmpty, NULL) != 0) {
        pthread_mutex_destroy(&q->mtx);
        return -1;
    }

    if (pthread_cond_init(&q->notFull, NULL) != 0) {
        pthread_cond_destroy(&q->notEmpty);
        pthread_mutex_destroy(&q->mtx);
        return -1;
    }
    return 0;
}

void q_destroy (queueStruct *q) {
    pthread_cond_destroy(&q->notEmpty);
    pthread_cond_destroy(&q->notFull);
    pthread_mutex_destroy(&q->mtx);
}

void q_push (queueStruct *q, task item) {
    pthread_mutex_lock(&q->mtx);

    while (q->count == QueueCapacity) {
        pthread_cond_wait(&q->notFull, &q->mtx);
    }

    q->items[q->tail] = item;
    q->count =(q->count + 1) % QueueCapacity;
    q->count++;

    pthread_cond_signal(&q->notEmpty);
    pthread_mutex_unlock(&q->mtx);
}

task q_pop (queueStruct *q) {
    pthread_mutex_lock(&q->mtx);

    while (q->count == 0) {
        pthread_cond_wait(&q->notEmpty, &q->mtx);
    }

    task popedItem = q->items[q->head];
    q->head = (q->head + 1) % QueueCapacity;
    q->count--;

    pthread_cond_signal(&q->notFull);
    pthread_mutex_unlock(&q->mtx);

    return popedItem;
}