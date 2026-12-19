#include <stdlib.h>
#include <cbrik/stack.h>
#include <cbrik/vector.h>

struct cbrik_stack {
  cbrik_vector *V;
};

cbrik_stack *cbrik_stack_create(void) 
{
  cbrik_stack *S = malloc(sizeof(struct cbrik_stack));
  if (S == NULL)
    return NULL;
  S->V = cbrik_vector_create();

  if (S->V == NULL) {
    free(S);
    return NULL;
  }

  return S;
}

void cbrik_stack_destroy(cbrik_stack *S)
{
  if (S == NULL)
    return;

  cbrik_vector_destroy(S->V);

  free(S);
}

bool cbrik_stack_push(cbrik_stack *S, int value)
{
  if (S == NULL)
    return false;

  return cbrik_vector_push(S->V, value);
}

bool cbrik_stack_pop(cbrik_stack *S)
{
  if (S == NULL)
    return false;

  return cbrik_vector_pop(S->V);
}

bool cbrik_stack_top(const cbrik_stack *S, int *out)
{
  if (S == NULL)
    return false;

  size_t i = cbrik_vector_size(S->V);
  
  if (i == 0)
    return false;

  return cbrik_vector_get(S->V, i-1, out);
}

size_t cbrik_stack_size(const cbrik_stack *S)
{
  if (S == NULL)
    return 0;

  return cbrik_vector_size(S->V);
}

bool cbrik_stack_is_empty(const cbrik_stack *S)
{
  return cbrik_stack_size(S) == 0;
}
