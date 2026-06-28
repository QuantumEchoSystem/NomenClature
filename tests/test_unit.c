/* Unit tests for NomenClature core functions */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../src/analyzer/soundex.h"
#include "../src/utils/safe_string.h"

static int tests_run = 0;
static int tests_passed = 0;

#define TEST(name) \
  static void test_##name(void); \
  static void run_test_##name(void) { \
    tests_run++; \
    printf("Running: %s...", #name); \
    test_##name(); \
    tests_passed++; \
    printf(" PASS\n"); \
  } \
  static void test_##name(void)

/* Test soundex algorithm */
TEST(soundex_basic)
{
  char result[5];
  soundex("Smith", result);
  assert(strcmp(result, "S530") == 0);
  
  soundex("Johnson", result);
  assert(strcmp(result, "J525") == 0);
}

TEST(soundex_similar_names)
{
  char r1[5], r2[5];
  soundex("Robert", r1);
  soundex("Rupert", r2);
  assert(strcmp(r1, r2) == 0);
}

/* Test safe string functions */
TEST(safe_string_copy)
{
  char dest[10];
  safe_strcpy (dest, sizeof (dest), "Hello");
  assert (strcmp (dest, "Hello") == 0);

  safe_strcpy (dest, sizeof (dest), "VeryLongString");
  assert(strlen(dest) < sizeof(dest));
}

int main(void)
{
  printf("Running NomenClature unit tests...\n\n");
  
  run_test_soundex_basic();
  run_test_soundex_similar_names();
  run_test_safe_string_copy();
  
  printf("\n%d/%d tests passed\n", tests_passed, tests_run);
  return (tests_run == tests_passed) ? 0 : 1;
}
