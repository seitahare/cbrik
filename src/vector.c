#include <stddef.h>
#include <cbrik/vector.h>
#include <stdlib.h>
#include <stdint.h>


struct cbrik_vector {
  int *data;
  size_t size;
  size_t capacity;
};

cbrik_vector *cbrik_vector_create(void) 
{
  cbrik_vector *V;

  V = malloc(sizeof(struct cbrik_vector));

  if (V == NULL) {
    return NULL;
  }

  V->data = malloc(4 * sizeof(int));

  if (V->data == NULL) {
    free(V);
    return NULL;
  }

  V->size = 0;

  V->capacity = 4;

  return V;

}

void cbrik_vector_destroy(cbrik_vector *V)
{
  if (V == NULL) {
    return;
  }

  free(V->data);

  free(V);
}

bool cbrik_vector_push(cbrik_vector *V, int value)
{
  if (V == NULL)
    return false;

  if (V->size == V->capacity) {
    if (V->capacity > SIZE_MAX / 2 / sizeof(int))
      return false;


    int *tmp = realloc(V->data, V->capacity * 2 * sizeof(int));

    if (tmp == NULL) {
      return false;
    }

    V->data = tmp;

    V->capacity = V->capacity * 2;
  }

  V->data[V->size] = value;
  
  V->size++;

  return true;
}

bool cbrik_vector_pop(cbrik_vector *V)
{
  if (V == NULL) {
    return false;
  }

  if (V->size == 0) {
    return false;
  }

  V->size--;

  return true;
}

bool cbrik_vector_get(const cbrik_vector *V, size_t index, int *out) 
{
  if (V == NULL) {
    return false;
  }

  if (out == NULL) {
    return false;
  }

  if (V->size <= index)
    return false;

  *out = V->data[index];

  return true;
}

bool cbrik_vector_set(cbrik_vector *V, size_t index, int value)
{
  if (V == NULL) {
    return false;
  }

  if (V->size <= index) {
    return false;
  }

  V->data[index] = value;

  return true;
}

size_t cbrik_vector_size(const cbrik_vector *V)
{
  if (V == NULL) {
    return 0;
  }

  return V->size;
}

size_t cbrik_vector_capacity(const cbrik_vector *V)
{
  if (V == NULL) {
    return 0;
  }

  return V->capacity;
}

    
