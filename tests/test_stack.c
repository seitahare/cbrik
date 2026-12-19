#include <cbrik/stack.h>
#include <assert.h>

int main(void)
{
  cbrik_stack *S = cbrik_stack_create();
  assert(S != NULL);
  assert(cbrik_stack_size(S) == 0);
  assert(cbrik_stack_is_empty(S));
  assert(cbrik_stack_push(S, 10));
  assert(cbrik_stack_push(S, 20));
  assert(cbrik_stack_push(S, 30));
  assert(cbrik_stack_size(S) == 3);
  assert(!cbrik_stack_is_empty(S));
  int out;
  assert(cbrik_stack_top(S, &out));
  assert(out == 30);
  assert(cbrik_stack_size(S) == 3);
  assert(cbrik_stack_pop(S));
  assert(cbrik_stack_size(S) == 2);
  assert(cbrik_stack_top(S, &out));
  assert(out == 20);
  assert(cbrik_stack_pop(S));
  assert(cbrik_stack_size(S) == 1);
  assert(cbrik_stack_top(S, &out));
  assert(out == 10);
  assert(cbrik_stack_pop(S));
  assert(cbrik_stack_size(S) == 0);
  assert(cbrik_stack_is_empty(S));
  assert(!cbrik_stack_pop(S));
  assert(!cbrik_stack_top(S, &out));
  assert(!cbrik_stack_push(NULL, 10));
  assert(!cbrik_stack_pop(NULL));
  assert(!cbrik_stack_top(NULL, &out));
  assert(cbrik_stack_size(NULL) == 0);
  assert(cbrik_stack_is_empty(NULL));
  cbrik_stack_destroy(NULL);
  assert(cbrik_stack_push(S, 50));
  assert(cbrik_stack_size(S) == 1);
  assert(cbrik_stack_top(S, &out));
  assert(out == 50);
  assert(!cbrik_stack_top(S, NULL));
  assert(cbrik_stack_push(S, 60));
  assert(cbrik_stack_push(S, 70));
  assert(cbrik_stack_push(S, 80));
  assert(cbrik_stack_push(S, 90));
  assert(cbrik_stack_size(S) == 5);
  assert(cbrik_stack_top(S, &out));
  assert(out == 90);
  assert(cbrik_stack_pop(S));
  assert(cbrik_stack_top(S, &out));
  assert(out == 80);
  assert(cbrik_stack_pop(S));
  assert(cbrik_stack_top(S, &out));
  assert(out == 70);
  assert(cbrik_stack_pop(S));
  assert(cbrik_stack_top(S, &out));
  assert(out == 60);
  assert(cbrik_stack_pop(S));
  assert(cbrik_stack_top(S, &out));
  assert(out == 50);
  assert(cbrik_stack_pop(S));
  assert(!cbrik_stack_top(S, &out));
  assert(cbrik_stack_is_empty(S));

  cbrik_stack_destroy(S);
}
