#include <stdlib.h>
#include <cbrik/bst.h>

struct node {
  int value;
  struct node *left;
  struct node *right;
};

struct cbrik_bst {
  struct node *root;
  size_t size;
};

cbrik_bst *cbrik_bst_create(void)
{
  struct cbrik_bst *B = malloc(sizeof(struct cbrik_bst));

  if (B == NULL)
    return NULL;

  B->root = NULL;

  B->size = 0;

  return B;
}

static void destroy_node(struct node *N)
{
  if (N == NULL)
    return;

  destroy_node(N->left);

  destroy_node(N->right);

  free(N);
}

void cbrik_bst_destroy(cbrik_bst *B)
{
  if (B == NULL)
    return;

  destroy_node(B->root);

  free(B);
}

static struct node *create_node(int value)
{
  struct node *N = malloc(sizeof(struct node));

  if (N == NULL)
    return NULL;

  N->value = value;

  N->left = NULL;
  N->right = NULL;

  return N;
}

bool cbrik_bst_insert(cbrik_bst *B, int value)
{
  if (B == NULL)
    return false;

  struct node *current = B->root;
  struct node *parent = NULL;

  while (current != NULL) {
    parent = current;
    if (value < current->value) {
      current = current->left;
    }
    else if (value > current->value) {
      current = current->right;
    }
    else {
      return false;
    }
  }

  struct node *N = create_node(value);

  if (N == NULL)
    return false;

  if (parent == NULL) {
    B->root = N;
  }
  else if (value < parent->value) {
    parent->left = N;
  }
  else if (value > parent->value) {
    parent->right = N;
  }

  B->size++;

  return true;

}

bool cbrik_bst_contains(const cbrik_bst *B, int value)
{
  if (B == NULL)
    return false;

  const struct node *current = B->root;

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

bool cbrik_bst_min(const cbrik_bst *B, int *out)
{
  if (B == NULL)
    return false;

  if (out == NULL)
    return false;

  if (B->root == NULL)
    return false;

  const struct node *current = B->root;

  while (current->left != NULL) {
    current = current->left;
  }

  *out = current->value;

  return true;
}

bool cbrik_bst_max(const cbrik_bst *B, int *out)
{
  if (B == NULL)
    return false;

  if (out == NULL)
    return false;

  if (B->root == NULL)
    return false;

  const struct node *current = B->root;

  while (current->right != NULL) {
    current = current->right;
  }
  *out = current->value;

  return true;
}

size_t cbrik_bst_size(const cbrik_bst *B)
{
  if (B == NULL)
    return 0;

  return B->size;
}

bool cbrik_bst_is_empty(const cbrik_bst *B)
{
  return cbrik_bst_size(B) == 0;
}

bool cbrik_bst_remove(cbrik_bst *B, int value)
{
  if (B == NULL)
    return false;

  struct node *current = B->root;
  struct node *parent = NULL;

  while (current != NULL) {
    if (current->value == value)
      break;

    parent = current;

    if (value < current->value) {
      current = current->left;
    }
    else if (value > current->value) {
      current = current->right;
    }
  }

  if (current == NULL)
    return false;

  if (current->left == NULL && current->right == NULL) {

    if (parent == NULL) {
      B->root = NULL;
    }
    else if (parent->left == current) {
      parent->left = NULL;
    }
    else if (parent->right == current) {
      parent->right = NULL;
    }

    free(current);
    B->size--;
    return true;
  }

  else if (current->left == NULL || current->right == NULL) {
    struct node *child;

    if (current->right == NULL)
      child = current->left;

    if (current->left == NULL)
      child = current->right;

    if (parent == NULL) {
      B->root = child;
    }

    else if (parent->left == current) {
      parent->left = child;
    }

    else if (parent->right == current) {
      parent->right = child;
    }

    free(current);
    B->size--;
    return true;
  }

  struct node *successor = current->right;
  struct node *successor_parent = current;

  while (successor->left != NULL) {
    successor_parent = successor;
    successor = successor->left;
  }

  current->value = successor->value;

  if (successor_parent == current) {
    successor_parent->right = successor->right;
  }
  else {
    successor_parent->left = successor->right;
  }

  free(successor);
  B->size--;
  return true;
}
