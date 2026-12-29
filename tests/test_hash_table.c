#include <cbrik/hash_table.h>
#include <assert.h>
#include <limits.h>

static void test_basic(void)
{
  cbrik_hash_table *H = cbrik_hash_table_create();

  assert(H != NULL);
  assert(cbrik_hash_table_size(H) == 0);
  assert(cbrik_hash_table_capacity(H) == 11);
  assert(cbrik_hash_table_is_empty(H));
  assert(cbrik_hash_table_load_factor(H) == 0.0);

  // Insert and collision
  assert(cbrik_hash_table_insert(H, 12));
  assert(cbrik_hash_table_insert(H, 23));
  assert(cbrik_hash_table_insert(H, 34));
  assert(cbrik_hash_table_insert(H, 45));

  assert(cbrik_hash_table_contains(H, 12));
  assert(cbrik_hash_table_contains(H, 23));
  assert(cbrik_hash_table_contains(H, 34));
  assert(cbrik_hash_table_contains(H, 45));
  assert(!cbrik_hash_table_contains(H, 100));

  assert(cbrik_hash_table_size(H) == 4);
  assert(!cbrik_hash_table_is_empty(H));

  // Duplicate
  assert(!cbrik_hash_table_insert(H, 23));
  assert(cbrik_hash_table_size(H) == 4);

  // Load factor
  double load = cbrik_hash_table_load_factor(H);

  assert(load > 0.3636);
  assert(load < 0.3637);

  // Remove middle
  assert(cbrik_hash_table_remove(H, 23));
  assert(!cbrik_hash_table_contains(H, 23));
  assert(cbrik_hash_table_size(H) == 3);

  // Remove head
  assert(cbrik_hash_table_remove(H, 45));
  assert(!cbrik_hash_table_contains(H, 45));

  // Remove tail
  assert(cbrik_hash_table_remove(H, 12));
  assert(!cbrik_hash_table_contains(H, 12));

  assert(cbrik_hash_table_contains(H, 34));
  assert(cbrik_hash_table_size(H) == 1);

  // Remove nonexistent value
  assert(!cbrik_hash_table_remove(H, 100));

  // Remove last node
  assert(cbrik_hash_table_remove(H, 34));
  assert(cbrik_hash_table_size(H) == 0);
  assert(cbrik_hash_table_is_empty(H));
  assert(cbrik_hash_table_load_factor(H) == 0.0);

  // Reuse empty table
  assert(cbrik_hash_table_insert(H, 50));
  assert(cbrik_hash_table_contains(H, 50));

  cbrik_hash_table_destroy(H);
}

static void test_rehash(void)
{
  cbrik_hash_table *H = cbrik_hash_table_create();

  assert(H != NULL);

  for (int i = 0; i < 11; i++) {
    assert(cbrik_hash_table_insert(H, i * 11 + 1));
  }

  assert(cbrik_hash_table_size(H) == 11);
  assert(cbrik_hash_table_capacity(H) == 11);
  assert(cbrik_hash_table_load_factor(H) == 1.0);

  // Duplicate should not trigger rehash
  assert(!cbrik_hash_table_insert(H, 1));
  assert(cbrik_hash_table_capacity(H) == 11);

  // First rehash: 11 -> 23
  assert(cbrik_hash_table_insert(H, 122));
  assert(cbrik_hash_table_size(H) == 12);
  assert(cbrik_hash_table_capacity(H) == 23);

  for (int i = 0; i < 12; i++) {
    assert(cbrik_hash_table_contains(H, i * 11 + 1));
  }

  // Multiple rehashes
  for (int i = 12; i < 100; i++) {
    assert(cbrik_hash_table_insert(H, i * 11 + 1));
  }

  assert(cbrik_hash_table_size(H) == 100);
  assert(cbrik_hash_table_capacity(H) == 191);

  // Verify all values after rehashing
  for (int i = 0; i < 100; i++) {
    assert(cbrik_hash_table_contains(H, i * 11 + 1));
  }

  // Remove all values
  for (int i = 0; i < 100; i++) {
    assert(cbrik_hash_table_remove(H, i * 11 + 1));
    assert(!cbrik_hash_table_contains(H, i * 11 + 1));
  }

  assert(cbrik_hash_table_size(H) == 0);
  assert(cbrik_hash_table_is_empty(H));

  cbrik_hash_table_destroy(H);
}

static void test_integer_limits(void)
{
  cbrik_hash_table *H = cbrik_hash_table_create();

  assert(H != NULL);

  int values[] = {0, -1, -100, INT_MIN, INT_MAX};

  for (size_t i = 0; i < 5; i++) {
    assert(cbrik_hash_table_insert(H, values[i]));
    assert(cbrik_hash_table_contains(H, values[i]));
  }

  assert(cbrik_hash_table_size(H) == 5);

  for (size_t i = 0; i < 5; i++) {
    assert(cbrik_hash_table_remove(H, values[i]));
    assert(!cbrik_hash_table_contains(H, values[i]));
  }

  assert(cbrik_hash_table_is_empty(H));

  cbrik_hash_table_destroy(H);
}

static void test_null(void)
{
  assert(!cbrik_hash_table_insert(NULL, 10));
  assert(!cbrik_hash_table_remove(NULL, 10));
  assert(!cbrik_hash_table_contains(NULL, 10));
  assert(cbrik_hash_table_size(NULL) == 0);
  assert(cbrik_hash_table_capacity(NULL) == 0);
  assert(cbrik_hash_table_load_factor(NULL) == 0.0);
  assert(cbrik_hash_table_is_empty(NULL));

  cbrik_hash_table_destroy(NULL);
}

int main(void)
{
  test_basic();
  test_rehash();
  test_integer_limits();
  test_null();

  return 0;
}
