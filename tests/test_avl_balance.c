#include <assert.h>
#include "../src/avl.c"

static int check_balance(const struct node *N)
{
  if (N == NULL)
    return 0;

  int left = check_balance(N->left);
  int right = check_balance(N->right);

  assert(abs(left - right) <= 1);

  int expected = 1 + (left > right ? left : right);

  assert(N->height == expected);

  return expected;
}

int main(void)
{
  // LL, RR, LR, RL
  int patterns[4][3] = {
    {30, 20, 10},
    {10, 20, 30},
    {30, 10, 20},
    {10, 30, 20}
  };

  for (int i = 0; i < 4; i++) {
    cbrik_avl *A = cbrik_avl_create();
    assert(A != NULL);

    for (int j = 0; j < 3; j++) {
      assert(cbrik_avl_insert(A, patterns[i][j]));
      check_balance(A->root);
    }

    assert(A->root->value == 20);
    assert(A->root->left->value == 10);
    assert(A->root->right->value == 30);
    assert(cbrik_avl_size(A) == 3);

    cbrik_avl_destroy(A);
  }

  // Stress test
  cbrik_avl *A = cbrik_avl_create();
  assert(A != NULL);

  for (int i = 0; i < 1000; i++) {
    assert(cbrik_avl_insert(A, i));
    check_balance(A->root);
  }

  assert(cbrik_avl_size(A) == 1000);

  for (int i = 0; i < 1000; i++) {
    assert(cbrik_avl_remove(A, i));
    check_balance(A->root);
    assert(!cbrik_avl_contains(A, i));
    assert(cbrik_avl_size(A) == (size_t)(999 - i));
  }

  assert(cbrik_avl_is_empty(A));
  assert(A->root == NULL);

  cbrik_avl_destroy(A);

  return 0;
}
