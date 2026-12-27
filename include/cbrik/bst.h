#ifndef CBRIK_BST_H
#define CBRIK_BST_H

#include <stddef.h>
#include <stdbool.h>

typedef struct cbrik_bst cbrik_bst;
cbrik_bst *cbrik_bst_create(void);
void cbrik_bst_destroy(cbrik_bst *B);
bool cbrik_bst_insert(cbrik_bst *B, int value);
bool cbrik_bst_remove(cbrik_bst *B, int value);
bool cbrik_bst_contains(const cbrik_bst *B, int value);
bool cbrik_bst_min(const cbrik_bst *B, int *out);
bool cbrik_bst_max(const cbrik_bst *B, int *out);
size_t cbrik_bst_size(const cbrik_bst *B);
bool cbrik_bst_is_empty(const cbrik_bst *B);

#endif
