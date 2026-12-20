#include <stdio.h>
#include "queue.h"

int main(void)
{
    Lane q;
    Vehicle v, out;
    int i;

    queue_init(&q);
    printf("Empty at start: %d (expect 1)\n", queue_is_empty(&q));
    printf("Dequeue on empty: %d (expect 0)\n", dequeue(&q, &out));

    for (i = 0; i < MAX_QUEUE; i++) {
        v.id = i;
        v.type = CAR;
        enqueue(&q, v);
    }
    printf("Full: %d (expect 1)\n", queue_is_full(&q));
    v.id = 999;
    printf("Enqueue on full: %d (expect 0)\n", enqueue(&q, v));

    dequeue(&q, &out);
    printf("First out id: %d (expect 0)\n", out.id);

    v.id = 500;
    v.type = AMBULANCE;
    enqueue(&q, v);
    printf("Has emergency: %d (expect 1)\n", queue_has_emergency(&q));

    return 0;
}