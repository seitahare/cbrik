#include <stddef.h>
#include <stdlib.h>
#include <cbrik/list.h>

struct node {
  int data;
  struct node *next;
};

struct cbrik_list {
  struct node *head;
  struct node *tail;
  size_t size;
};

struct cbrik_list *cbrik_list_create (void) {

  struct cbrik_list *N;

  N = malloc(sizeof(struct cbrik_list));

  if (N == NULL) {
    return NULL;
  }

  N->head = NULL;
  N->tail = NULL;
  N->size = 0;

  return N;

}

void cbrik_list_destroy(cbrik_list *L)
{
  if (L == NULL) {
    return;
  }

  while (L->head != NULL) {
    struct node *N = L->head->next;
    free(L->head);
    L->head = N;
  }

  free(L);
}

bool cbrik_list_push_front(cbrik_list *L, int value) 
{
  if (L == NULL) {
    return false;
  }

  struct node *N;

  N = malloc(sizeof(struct node));

  if (N == NULL) {
    return false;
  }

  N->data = value;
  N->next = L->head;

  L->head = N;

  if (L->size == 0) {
    L->tail = N;
  }

  L->size += 1;

  return true;
}

bool cbrik_list_push_back(cbrik_list *L, int value) 
{
  if (L == NULL) {
    return false;
  }

  struct node *N;

  N = malloc(sizeof(struct node));

  if (N == NULL) {
    return false;
  }

  N->data = value;
  N->next = NULL;

  if (L->size == 0) {
    L->head = N;
  } else {
    L->tail->next = N;
  }

  L->tail = N;

  L->size += 1;

  return true;
}

bool cbrik_list_pop_front(cbrik_list *L) 
{
  if (L == NULL || L->size == 0) 
    return false;

  struct node *N = L->head->next;
  free(L->head);
  L->head = N;

  L->size -= 1;

  if (L->size == 0) {
    L->tail = NULL;
  }

  return true;
}

bool cbrik_list_pop_back(cbrik_list *L)
{
  if (L == NULL || L->size == 0)
    return false;

  if (L->size == 1) {
    return cbrik_list_pop_front(L);
  }

  struct node *N = L->head;
  while (N->next != L->tail) {
    N = N->next;
  }

  free(L->tail);
  N->next = NULL;
  L->tail = N;
  L->size -= 1;

  return true;
}

bool cbrik_list_insert(cbrik_list *L, size_t index, int value)
{
  if (L == NULL ) 
    return false;

  if (index > L->size)
    return false;

  if (index == 0) {
    return cbrik_list_push_front(L, value);
  }

  if (index == L->size) {
    return cbrik_list_push_back(L, value);
  }

  struct node *P = L->head;

  for (size_t i = 0; i < index - 1; i++) {
    P = P->next;
  }

  struct node *N = malloc(sizeof(struct node));

  if (N == NULL)
    return false;

  N->data = value;
  N->next = P->next;
  P->next = N;

  L->size += 1;

  return true;
}

bool cbrik_list_remove(cbrik_list *L, size_t index)
{
  if (L == NULL)
    return false;

  if (index >= L->size)
    return false;

  if (index == 0) {
    return cbrik_list_pop_front(L);
  }

  if (index == L->size - 1) {
    return cbrik_list_pop_back(L);
  }

  struct node *P = L->head;

  for (size_t i = 0; i < index - 1; i++) {
    P = P->next;
  }

  struct node *N = P->next;

  P->next = N->next;
  free(N);

  L->size -= 1;

  return true;
}

bool cbrik_list_get(const cbrik_list *L, size_t index, int *out)
{
  if (L == NULL)
    return false;

  if (out == NULL)
    return false;

  if (index >= L->size)
    return false;

  const struct node *N = L->head;

  for (size_t i = 0; i < index; i++) {
    N = N->next;
  }

  *out = N->data;

  return true;
}

bool cbrik_list_set(cbrik_list *L, size_t index, int value)
{
  if (L == NULL)
    return false;

  if (index >= L->size)
    return false;

  struct node *N = L->head;

  for (size_t i = 0; i < index; i++) {
    N = N->next;
  }

  N->data = value;

  return true;
}

size_t cbrik_list_size(const cbrik_list *L)
{
  if (L == NULL)
    return 0;

  return L->size;
}
