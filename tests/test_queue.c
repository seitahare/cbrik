#include <cbrik/queue.h>
#include <assert.h>

int main(void)
{
  cbrik_queue *Q = cbrik_queue_create();
  assert(Q != NULL);
  assert(cbrik_queue_size(Q) == 0);
  assert(cbrik_queue_is_empty(Q));
  assert(cbrik_queue_enqueue(Q, 10));
  assert(cbrik_queue_enqueue(Q, 20));
  assert(cbrik_queue_enqueue(Q, 30));
  assert(cbrik_queue_size(Q) == 3);
  assert(!cbrik_queue_is_empty(Q));
  int out;
  assert(cbrik_queue_front(Q, &out));
  assert(out == 10);
  assert(cbrik_queue_size(Q) == 3);
  assert(cbrik_queue_dequeue(Q));
  assert(cbrik_queue_size(Q) == 2);
  assert(cbrik_queue_front(Q, &out));
  assert(out == 20);
  assert(cbrik_queue_dequeue(Q));
  assert(cbrik_queue_size(Q) == 1);
  assert(cbrik_queue_front(Q, &out));
  assert(out == 30);
  assert(cbrik_queue_dequeue(Q));
  assert(cbrik_queue_size(Q) == 0);
  assert(cbrik_queue_is_empty(Q));
  assert(!cbrik_queue_dequeue(Q));
  assert(!cbrik_queue_front(Q, &out));
  assert(!cbrik_queue_enqueue(NULL, 10));
  assert(!cbrik_queue_dequeue(NULL));
  assert(!cbrik_queue_front(NULL, &out));
  assert(cbrik_queue_size(NULL) == 0);
  assert(cbrik_queue_is_empty(NULL));
  cbrik_queue_destroy(NULL);
  assert(cbrik_queue_enqueue(Q, 40));
  assert(cbrik_queue_enqueue(Q, 50));
  assert(cbrik_queue_size(Q) == 2);
  assert(cbrik_queue_front(Q, &out));
  assert(out == 40);
  assert(!cbrik_queue_front(Q, NULL));
  assert(cbrik_queue_dequeue(Q));
  assert(cbrik_queue_enqueue(Q, 60));
  assert(cbrik_queue_front(Q, &out));
  assert(out == 50);
  assert(cbrik_queue_size(Q) == 2);
  assert(cbrik_queue_dequeue(Q));
  assert(cbrik_queue_dequeue(Q));
  assert(cbrik_queue_is_empty(Q));
  cbrik_queue_destroy(Q);

}
