#ifndef QUEUE_H
#define QUEUE_H

#include <net/if.h>
#include <pthread.h>

# define QueueCapacity 5;

typedef enum {
    TaskScanLinks,
    TaskSTOP
} taskKind;

typedef struct {
    taskKind kind;
    char ifName[IF_NAMESIZE];
} task;

typedef struct {
    task items[QueueCapacity];
    int count;
    int tail;
    int head;
    pthread_mutex_t mtx;
    pthread_cond_t notFull;
    pthread_cond_t notEmpty;
} queueStruct;

int q_init (queueStruct *q);
void q_destroy (queueStruct *q);
void q_push (queueStruct *q, task item);
task q_pop (queueStruct *q);

#endif
