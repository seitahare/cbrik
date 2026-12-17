#include <cbrik/list.h>
#include <assert.h>
#include <stdio.h>

int main(void)
{
  cbrik_list *L = cbrik_list_create();
  assert(L != NULL);
  assert(cbrik_list_size(L) == 0);

  assert(cbrik_list_push_front(L, 20) == true);
  assert(cbrik_list_push_front(L, 10) == true);
  assert(cbrik_list_push_back(L, 30) == true);
  int value;

  assert(cbrik_list_get(L, 0, &value));
  assert(value == 10);

  assert(cbrik_list_get(L, 1, &value));
  assert(value == 20);

  assert(cbrik_list_get(L, 2, &value));
  assert(value == 30);

  assert(cbrik_list_size(L) == 3);

  assert(cbrik_list_insert(L, 1, 15));
  assert(cbrik_list_size(L) == 4);
  assert(cbrik_list_get(L, 1, &value));
  assert(value == 15);

  assert(cbrik_list_set(L, 2, 100));
  assert(cbrik_list_get(L, 2, &value));
  assert(value == 100);
  assert(cbrik_list_size(L) == 4);

  assert(cbrik_list_remove(L, 1));
  assert(cbrik_list_size(L) == 3);

  assert(cbrik_list_get(L, 0, &value));
  assert(value == 10);


  assert(cbrik_list_get(L, 1, &value));
  assert(value == 100);

  assert(cbrik_list_get(L, 2, &value));
  assert(value == 30);

  assert(cbrik_list_pop_front(L));
  assert(cbrik_list_size(L) == 2);
  assert(cbrik_list_get(L, 0, &value));
  assert(value == 100);
  assert(cbrik_list_get(L, 1, &value));
  assert(value == 30);
  assert(cbrik_list_pop_back(L));
  assert(cbrik_list_size(L) == 1);
  assert(cbrik_list_get(L, 0, &value));
  assert(value == 100);
  assert(cbrik_list_pop_back(L));
  assert(cbrik_list_size(L) == 0);
  assert(cbrik_list_pop_front(L) == false);
  assert(cbrik_list_pop_back(L) == false);

  assert(cbrik_list_insert(L, 0, 50));
  assert(cbrik_list_size(L) == 1);

  assert(cbrik_list_get(L, 0, &value));
  assert(value == 50);

  assert(!cbrik_list_get(L, 1, &value));
  assert(!cbrik_list_set(L, 1, 100));
  assert(!cbrik_list_remove(L, 1));
  assert(!cbrik_list_insert(L, 2, 100));

  assert(!cbrik_list_push_front(NULL, 10));
  assert(!cbrik_list_push_back(NULL, 10));
  assert(!cbrik_list_pop_front(NULL));
  assert(!cbrik_list_pop_back(NULL));
  assert(!cbrik_list_insert(NULL, 0, 10));
  assert(!cbrik_list_remove(NULL, 0));
  assert(!cbrik_list_get(NULL, 0, &value));
  assert(!cbrik_list_get(L, 0, NULL));
  assert(!cbrik_list_set(NULL, 0, 10));
  assert(cbrik_list_size(NULL) == 0);

  cbrik_list_destroy(NULL);
  
  cbrik_list_destroy(L);

  return 0;
}
