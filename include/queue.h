#ifndef QUEUE_H
#define QUEUE_H

#include "common.h"

void queue_init(Lane *q);
int  queue_is_empty(const Lane *q);
int  queue_is_full(const Lane *q);
int  queue_size(const Lane *q);
int  enqueue(Lane *q, Vehicle v);
int  dequeue(Lane *q, Vehicle *out);
int  queue_has_emergency(const Lane *q);

#endif