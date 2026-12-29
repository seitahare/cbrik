#ifndef CBRIK_AVL_H
#define CBRIK_AVL_H

#include <stddef.h>
#include <stdbool.h>

typedef struct cbrik_avl cbrik_avl;
cbrik_avl *cbrik_avl_create(void);
void cbrik_avl_destroy(cbrik_avl *A);
bool cbrik_avl_insert(cbrik_avl *A, int value);
bool cbrik_avl_remove(cbrik_avl *A, int value);
bool cbrik_avl_contains(const cbrik_avl *A, int value);
bool cbrik_avl_min(const cbrik_avl *A, int *out);
bool cbrik_avl_max(const cbrik_avl *A, int *out);
size_t cbrik_avl_size(const cbrik_avl *A);
bool cbrik_avl_is_empty(const cbrik_avl *A);

#endif 
