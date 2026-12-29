#include <stdlib.h>
#include <stdint.h>
#include <cbrik/hash_table.h>

struct node {
  int value;
  struct node *next;
};

struct cbrik_hash_table {
  struct node **buckets;
  size_t size;
  size_t capacity;
};

cbrik_hash_table *cbrik_hash_table_create(void)
{
  cbrik_hash_table *H = malloc(sizeof(cbrik_hash_table));

  if (H == NULL)
    return NULL;

  H->size = 0;
  H->capacity = 11;

  H->buckets = calloc(H->capacity, sizeof(struct node *));
  if (H->buckets == NULL) {
    free(H);
    return NULL;
  }
  return H;
}

void cbrik_hash_table_destroy(cbrik_hash_table *H)
{
  if (H == NULL)
    return;

  for (size_t i = 0; i < H->capacity; i++) {
    struct node *current = H->buckets[i];

    while (current != NULL) {
      struct node *next = current->next;

      free(current);
      current = next;
    }
  }

  free(H->buckets);
  free(H);
}

static size_t hash(int value, size_t capacity)
{
  return (size_t)(unsigned int)value % capacity;
}

static bool rehash(cbrik_hash_table *H)
{
  if (H->capacity > (SIZE_MAX - 1) / 2)
    return false;

  size_t new_capacity = H->capacity * 2 + 1;

  if (new_capacity > SIZE_MAX / sizeof(struct node *))
    return false;

  struct node **new_buckets = calloc(new_capacity, sizeof(struct node *));
  if (new_buckets == NULL)
    return false;

  for (size_t i = 0; i < H->capacity; i++) {
    struct node *current = H->buckets[i];

    while (current != NULL) {
      struct node *next = current->next;
      size_t index = hash(current->value, new_capacity);
      current->next = new_buckets[index];
      new_buckets[index] = current;
      current = next;
    }
  }
  free(H->buckets);
  H->buckets = new_buckets;
  H->capacity = new_capacity;
  return true;
}

bool cbrik_hash_table_contains(const cbrik_hash_table *H, int value)
{
  if (H == NULL)
    return false;

  size_t index = hash(value,H->capacity);

  const struct node *current = H->buckets[index];

  while (current != NULL) {
    if (current->value == value) {
      return true;
    }
    current = current->next;
  }

  return false;
}

bool cbrik_hash_table_insert(cbrik_hash_table *H, int value)
{
  if (H == NULL)
    return false;

  if (cbrik_hash_table_contains(H, value))
    return false;

  if (H->size == H->capacity) {
    if (!rehash(H))
      return false;
  }

  size_t index = hash(value, H->capacity);

  struct node *N = malloc(sizeof(struct node));

  if (N == NULL)
    return false;

  N->value = value;
  N->next = H->buckets[index];
  H->buckets[index] = N;

  H->size++;

  return true;
}

bool cbrik_hash_table_remove(cbrik_hash_table *H, int value)
{
  if (H == NULL)
    return false;

  size_t index = hash(value, H->capacity);

  struct node *current = H->buckets[index];
  struct node *prev = NULL;

  while (current != NULL) {
    if (current->value == value)
      break;

    prev = current;
    current = current->next;
  }

  if (current == NULL)
    return false;

  else if (prev == NULL) {
    H->buckets[index] = current->next;
  }
  else {
    prev->next = current->next;
  }

  free(current);
  H->size--;
  return true;
}

size_t cbrik_hash_table_size(const cbrik_hash_table *H)
{
  if (H == NULL)
    return 0;

  return H->size;
}

size_t cbrik_hash_table_capacity(const cbrik_hash_table *H)
{
  if (H == NULL)
    return 0;

  return H->capacity;
}

bool cbrik_hash_table_is_empty(const cbrik_hash_table *H)
{
  return cbrik_hash_table_size(H) == 0;
}

double cbrik_hash_table_load_factor(const cbrik_hash_table *H)
{
  if (H == NULL)
    return 0.0;

  return (double)H->size / H->capacity;
}

