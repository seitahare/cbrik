#ifndef CBRIK_STACK_H
#define CBRIK_STACK_H

#include <stddef.h>
#include <stdbool.h>

typedef struct cbrik_stack cbrik_stack;

cbrik_stack *cbrik_stack_create(void);
void cbrik_stack_destroy(cbrik_stack *S);
bool cbrik_stack_push(cbrik_stack *S, int value);
bool cbrik_stack_pop(cbrik_stack *S);
bool cbrik_stack_top(const cbrik_stack *S, int *out);
size_t cbrik_stack_size(const cbrik_stack *S);
bool cbrik_stack_is_empty(const cbrik_stack *S);

#endif
