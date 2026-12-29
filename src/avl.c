#include <stdlib.h>
#include <cbrik/avl.h>

struct node {
  int value;
  struct node *left;
  struct node *right;
  int height;
};

struct cbrik_avl {
  struct node *root;
  size_t size;
};

cbrik_avl *cbrik_avl_create(void)
{
  cbrik_avl *A = malloc(sizeof(struct cbrik_avl));

  if (A == NULL)
    return NULL;

  A->root = NULL;
  A->size = 0;

  return A;
}

static struct node *create_node(int value)
{
  struct node *N = malloc(sizeof(struct node));

  if (N == NULL)
    return NULL;

  N->value = value;
  N->left = NULL;
  N->right = NULL;
  N->height = 1;

  return N;
}

static void destroy_node(struct node *N)
{
  if (N == NULL)
    return;

  destroy_node(N->left);
  destroy_node(N->right);
  free(N);
}

void cbrik_avl_destroy(cbrik_avl *A)
{
  if (A == NULL)
    return;

  destroy_node(A->root);
  free(A);
}

static int height(const struct node *N)
{
  if (N == NULL)
    return 0;

  return N->height;
}

static void update_height(struct node *N)
{
  int left_height = height(N->left);
  int right_height = height(N->right);

  if (left_height > right_height) {
    N->height = left_height + 1;
  }
  else {
    N->height = right_height + 1;
  }
}

static int balance_factor(const struct node *N)
{
  if (N == NULL)
    return 0;

  int left_height = height(N->left);
  int right_height = height(N->right);

  return left_height - right_height;
}

static struct node *rotate_right(struct node *N)
{
  struct node *X = N->left;
  struct node *T = X->right;

  X->right = N;
  N->left = T;

  update_height(N);
  update_height(X);

  return X;
}

static struct node *rotate_left(struct node *N)
{
  struct node *X = N->right;
  struct node *T = X->left;

  X->left = N;
  N->right = T;

  update_height(N);
  update_height(X);

  return X;
}

static struct node *rebalance(struct node *N)
{
  update_height(N);

  int BF = balance_factor(N);

  if (BF > 1 && balance_factor(N->left) >= 0) {
    return rotate_right(N);
  }

  if (BF < -1 && balance_factor(N->right) <= 0) {
    return rotate_left(N);
  }

  if (BF > 1 && balance_factor(N->left) < 0) {
    N->left = rotate_left(N->left);
    return rotate_right(N);
  }

  if (BF < -1 && balance_factor(N->right) > 0) {
    N->right = rotate_right(N->right);
    return rotate_left(N);
  }

  return N;
}

static struct node *insert_node(struct node *N, int value, bool *inserted)
{
  if (N == NULL) {
    struct node *new_node = create_node(value);

    if (new_node == NULL) {
      *inserted = false;
      return NULL;
    }

    *inserted = true;
    return new_node;
  }

  if (value < N->value) {
    N->left = insert_node(N->left, value, inserted);
  }
  else if (value > N->value) {
    N->right = insert_node(N->right, value, inserted);
  }
  else {
    *inserted = false;
    return N;
  }

  return rebalance(N);
}

bool cbrik_avl_insert(cbrik_avl *A, int value)
{
  if (A == NULL)
    return false;

  bool inserted = false;

  A->root = insert_node(A->root, value, &inserted);

  if (inserted == false)
    return false;

  A->size++;

  return true;
}

static struct node *remove_node(struct node *N, int value, bool *removed)
{
  if (N == NULL) {
    *removed = false;
    return NULL;
  }

  if (value < N->value) {
    N->left = remove_node(N->left, value, removed);
  }

  else if (value > N->value) {
    N->right = remove_node(N->right, value, removed);
  }

  else {
    *removed = true;

    if (N->left == NULL && N->right == NULL) {
      free(N);
      return NULL;
    }

    else if (N->left == NULL || N->right == NULL) {
      struct node *child;

      if (N->left == NULL) {
        child = N->right;
      }
      else {
        child = N->left;
      }

      free(N);

      return child;
    }

    else {
      struct node *successor = N->right;

      while (successor->left != NULL) {
        successor = successor->left;
      }

      N->value = successor->value;
      N->right = remove_node(N->right, successor->value, removed);
    }
  }
  return rebalance(N);
}

bool cbrik_avl_remove(cbrik_avl *A, int value)
{
  if (A == NULL)
    return false;

  bool removed = false;

  A->root = remove_node(A->root, value, &removed);

  if (removed == false)
    return false;

  A->size--;

  return true;
}

bool cbrik_avl_contains(const cbrik_avl *A, int value) 
{
  if (A == NULL)
    return false;

  const struct node *current = A->root;

  while (current != NULL) {
    if (value < current->value) {
      current = current->left;
    }
    else if (value > current->value) {
      current = current->right;
    }
    else {
      return true;
    }
  }

  return false;
}

bool cbrik_avl_min(const cbrik_avl *A, int *out)
{
  if (A == NULL)
    return false;

  if (out == NULL)
    return false;

  if (A->root == NULL)
    return false;

  const struct node *current = A->root;

  while (current->left != NULL) {
    current = current->left;
  }

  *out = current->value;

  return true;
}

bool cbrik_avl_max(const cbrik_avl *A, int *out)
{
  if (A == NULL)
    return false;

  if (out == NULL)
    return false;

  if (A->root == NULL)
    return false;

  const struct node *current = A->root;

  while (current->right != NULL) {
    current = current->right;
  }
  *out = current->value;

  return true;
}

size_t cbrik_avl_size(const cbrik_avl *A)
{
  if (A == NULL)
    return 0;

  return A->size;
}

bool cbrik_avl_is_empty(const cbrik_avl *A)
{
  return cbrik_avl_size(A) == 0;
}
