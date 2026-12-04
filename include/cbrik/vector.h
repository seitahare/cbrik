#ifndef CBRIK_VECTOR_H
#define CBRIK_VECTOR_H

#include <stddef.h>
#include <stdbool.h>

typedef struct cbrik_vector cbrik_vector;

cbrik_vector *cbrik_vector_create(void);

void cbrik_vector_destroy(cbrik_vector *V);

bool cbrik_vector_push(cbrik_vector *V, int value);

bool cbrik_vector_pop(cbrik_vector *V);

bool cbrik_vector_get(const cbrik_vector *V, size_t index, int *out);

bool cbrik_vector_set(cbrik_vector *V, size_t index, int value);  

size_t cbrik_vector_size(const cbrik_vector *V);

size_t cbrik_vector_capacity(const cbrik_vector *V);

#endif
