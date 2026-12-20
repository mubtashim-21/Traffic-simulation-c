#include "queue.h"

void queue_init(Lane *q)
{
    q->front = 0;
    q->rear = 0;
    q->count = 0;
}

int queue_is_empty(const Lane *q)
{
    return q->count == 0;
}

int queue_is_full(const Lane *q)
{
    return q->count == MAX_QUEUE;
}

int queue_size(const Lane *q)
{
    return q->count;
}

int enqueue(Lane *q, Vehicle v)
{
    if (queue_is_full(q))
        return 0;

    q->queue[q->rear] = v;
    q->rear = (q->rear + 1) % MAX_QUEUE;
    q->count++;
    return 1;
}

int dequeue(Lane *q, Vehicle *out)
{
    if (queue_is_empty(q))
        return 0;

    *out = q->queue[q->front];
    q->front = (q->front + 1) % MAX_QUEUE;
    q->count--;
    return 1;
}

int queue_has_emergency(const Lane *q)
{
    int i, idx;

    for (i = 0; i < q->count; i++) {
        idx = (q->front + i) % MAX_QUEUE;
        if (q->queue[idx].type == AMBULANCE)
            return 1;
    }
    return 0;
}