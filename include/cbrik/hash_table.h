#ifndef CBRIK_HASH_TABLE_H
#define CBRIK_HASH_TABLE_H

#include <stddef.h>
#include <stdbool.h>

typedef struct cbrik_hash_table cbrik_hash_table;

cbrik_hash_table *cbrik_hash_table_create(void);
void cbrik_hash_table_destroy(cbrik_hash_table *H);
bool cbrik_hash_table_insert(cbrik_hash_table *H, int value);
bool cbrik_hash_table_remove(cbrik_hash_table *H, int value);
bool cbrik_hash_table_contains(const cbrik_hash_table *H, int value);
size_t cbrik_hash_table_size(const cbrik_hash_table *H);
size_t cbrik_hash_table_capacity(const cbrik_hash_table *H);
double cbrik_hash_table_load_factor(const cbrik_hash_table *H);
bool cbrik_hash_table_is_empty(const cbrik_hash_table *H);

#endif
