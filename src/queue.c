#include <stdlib.h>
#include <cbrik/queue.h>
#include <cbrik/list.h>

struct cbrik_queue {
  cbrik_list *L;
};

cbrik_queue *cbrik_queue_create(void)
{
  cbrik_queue *Q = malloc(sizeof(struct cbrik_queue));

  if (Q == NULL)
    return NULL;

  Q->L = cbrik_list_create();

  if (Q->L == NULL) {
    free(Q);
    return NULL;
  }

  return Q;
}

void cbrik_queue_destroy(cbrik_queue *Q)
{
  if (Q == NULL)
    return;

  cbrik_list_destroy(Q->L);
  free(Q);
}

bool cbrik_queue_enqueue(cbrik_queue *Q, int value)
{
  if (Q == NULL)
    return false;

  return cbrik_list_push_back(Q->L, value);
}

bool cbrik_queue_dequeue(cbrik_queue *Q)
{
  if (Q == NULL)
    return false;

  return cbrik_list_pop_front(Q->L);
}

bool cbrik_queue_front(const cbrik_queue *Q, int *out)
{
  if (Q == NULL)
    return false;

  return cbrik_list_get(Q->L, 0, out);
}

size_t cbrik_queue_size(const cbrik_queue *Q)
{
  if (Q == NULL)
    return 0;

  return cbrik_list_size(Q->L);
}

bool cbrik_queue_is_empty(const cbrik_queue *Q)
{
  return cbrik_queue_size(Q) == 0;
}
