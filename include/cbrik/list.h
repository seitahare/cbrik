#ifndef CBRIK_LIST_H
#define CBRIK_LIST_H

#include <stddef.h>
#include <stdbool.h>

typedef struct cbrik_list cbrik_list;

cbrik_list *cbrik_list_create(void);
void cbrik_list_destroy(cbrik_list *L);
bool cbrik_list_push_front(cbrik_list *L, int value);
bool cbrik_list_push_back(cbrik_list *L, int value);
bool cbrik_list_pop_front(cbrik_list *L);
bool cbrik_list_pop_back(cbrik_list *L);
bool cbrik_list_insert(cbrik_list *L, size_t index, int value);
bool cbrik_list_remove(cbrik_list *L, size_t index);
bool cbrik_list_get(const cbrik_list *L, size_t index, int *out);
bool cbrik_list_set(cbrik_list *L, size_t index, int value);
size_t cbrik_list_size(const cbrik_list *L);

#endif
