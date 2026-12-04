#include <cbrik/vector.h>
#include <assert.h>

int main(void)
{
  cbrik_vector *V = cbrik_vector_create();

  assert(V != NULL);
  assert(cbrik_vector_size(V) == 0);
  assert(cbrik_vector_capacity(V) == 4);

  assert(cbrik_vector_push(V, 10));
  assert(cbrik_vector_size(V) == 1);
  assert(cbrik_vector_capacity(V) == 4);
  int i;
  assert(cbrik_vector_get(V, 0, &i));
  assert(i == 10);

  assert(cbrik_vector_push(V, 20));
  assert(cbrik_vector_push(V, 30));
  assert(cbrik_vector_push(V, 40));

  assert(cbrik_vector_size(V) == 4);
  assert(cbrik_vector_capacity(V) == 4);

  assert(cbrik_vector_push(V, 50));

  assert(cbrik_vector_size(V) == 5);
  assert(cbrik_vector_capacity(V) == 8);

  int q;

  for (size_t j = 0; j < cbrik_vector_size(V); j++) {
    assert(cbrik_vector_get(V, j, &q));
    assert(q == (int)(j + 1) * 10);
  }

  assert(cbrik_vector_pop(V));
  assert(cbrik_vector_size(V) == 4);
  assert(cbrik_vector_capacity(V) == 8);
  assert(cbrik_vector_get(V, 3, &q));
  assert(q == 40);
  assert(!cbrik_vector_get(V, 4, &q));

  assert(cbrik_vector_set(V, 2, 100));
  assert(cbrik_vector_get(V, 2, &q));
  assert(q == 100);
  assert(cbrik_vector_size(V) == 4);
  assert(cbrik_vector_capacity(V) == 8);
  assert(!cbrik_vector_set(V, 4, 100));

  assert(!cbrik_vector_push(NULL, 10));
  assert(!cbrik_vector_pop(NULL));
  assert(!cbrik_vector_get(NULL, 2, &q));
  assert(!cbrik_vector_get(V, 2, NULL));
  assert(!cbrik_vector_set(NULL, 3, 40));
  assert(cbrik_vector_size(NULL) == 0);
  assert(cbrik_vector_capacity(NULL) == 0);
  cbrik_vector *H = cbrik_vector_create();
  assert(H != NULL);
  assert(!cbrik_vector_pop(H));
  cbrik_vector_destroy(H);
  cbrik_vector_destroy(NULL);


  cbrik_vector_destroy(V);

  return 0;
}
