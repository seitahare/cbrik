#include <cbrik/bst.h>
#include <assert.h>

int main(void)
{
  cbrik_bst *B = cbrik_bst_create();
  assert(B != NULL);
  assert(cbrik_bst_size(B) == 0);
  assert(cbrik_bst_is_empty(B));
  assert(cbrik_bst_insert(B, 20));
  assert(cbrik_bst_insert(B, 30));
  assert(cbrik_bst_insert(B, 50));
  assert(cbrik_bst_insert(B, 40));
  assert(cbrik_bst_contains(B, 40));
  int out;
  assert(cbrik_bst_min(B, &out));
  assert(out == 20);
  assert(cbrik_bst_max(B, &out));
  assert(out == 50);
  assert(!cbrik_bst_insert(B, 20));
  assert(cbrik_bst_remove(B, 40));
  assert(!cbrik_bst_contains(B, 40));
  assert(cbrik_bst_size(B) == 3);
  assert(cbrik_bst_remove(B, 30));
  assert(!cbrik_bst_contains(B, 30));
  assert(cbrik_bst_contains(B, 50));
  assert(cbrik_bst_size(B) == 2);
  assert(cbrik_bst_insert(B, 10));
  assert(cbrik_bst_contains(B, 10));
  assert(cbrik_bst_insert(B, 40));
  assert(cbrik_bst_contains(B, 40));
  assert(cbrik_bst_insert(B, 60));
  assert(cbrik_bst_contains(B, 60));
  assert(cbrik_bst_remove(B, 50));
  assert(!cbrik_bst_contains(B, 50));
  assert(cbrik_bst_contains(B, 40));
  assert(cbrik_bst_contains(B, 60));
  assert(cbrik_bst_size(B) == 4);
  assert(cbrik_bst_remove(B, 20));
  assert(!cbrik_bst_contains(B, 20));
  assert(cbrik_bst_contains(B, 10));
  assert(cbrik_bst_contains(B, 40));
  assert(cbrik_bst_contains(B, 60));
  assert(cbrik_bst_size(B) == 3);
  assert(cbrik_bst_min(B, &out));
  assert(out == 10);
  assert(cbrik_bst_max(B, &out));
  assert(out == 60);
  // Remove a nonexistent value
  assert(!cbrik_bst_remove(B, 100));
  assert(cbrik_bst_size(B) == 3);

  // Remove all nodes
  assert(cbrik_bst_remove(B, 10));
  assert(cbrik_bst_size(B) == 2);

  assert(cbrik_bst_remove(B, 60));
  assert(cbrik_bst_size(B) == 1);

  assert(cbrik_bst_remove(B, 40));
  assert(cbrik_bst_size(B) == 0);
  assert(cbrik_bst_is_empty(B));

  // Empty tree
  assert(!cbrik_bst_remove(B, 10));
  assert(!cbrik_bst_contains(B, 10));
  assert(!cbrik_bst_min(B, &out));
  assert(!cbrik_bst_max(B, &out));

  // NULL arguments
  assert(!cbrik_bst_insert(NULL, 10));
  assert(!cbrik_bst_remove(NULL, 10));
  assert(!cbrik_bst_contains(NULL, 10));
  assert(!cbrik_bst_min(NULL, &out));
  assert(!cbrik_bst_max(NULL, &out));
  assert(cbrik_bst_size(NULL) == 0);
  assert(cbrik_bst_is_empty(NULL));
  cbrik_bst_destroy(NULL);

  // Reuse an empty tree
  assert(cbrik_bst_insert(B, 100));
  assert(cbrik_bst_size(B) == 1);
  assert(!cbrik_bst_is_empty(B));
  assert(cbrik_bst_contains(B, 100));
  assert(!cbrik_bst_min(B, NULL));
  assert(!cbrik_bst_max(B, NULL));

  cbrik_bst_destroy(B);

  return 0;
}
