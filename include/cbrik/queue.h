#ifndef CBRIK_QUEUE_H
#define CBRIK_QUEUE_H

#include <stddef.h>
#include <stdbool.h>

typedef struct cbrik_queue cbrik_queue;
cbrik_queue *cbrik_queue_create(void);
void cbrik_queue_destroy(cbrik_queue *Q);
bool cbrik_queue_enqueue(cbrik_queue *Q, int value);
bool cbrik_queue_dequeue(cbrik_queue *Q);
bool cbrik_queue_front(const cbrik_queue *Q, int *out);
size_t cbrik_queue_size(const cbrik_queue *Q);
bool cbrik_queue_is_empty(const cbrik_queue *Q);

#endif

