/* Unit tests for NomenClature core functions */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../src/analyzer/soundex.h"
#include "../src/utils/safe_string.h"
#include "../src/analyzer/style_check.h"
#include "../src/analyzer/semantic_check.h"
#include "../src/analyzer/context_check.h"
#include "../src/parser/parser.h"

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

/* ── Soundex ──────────────────────────────────────────────────────────────── */

TEST(soundex_basic)
{
  char result[5];
  soundex("Smith", result);
  assert(strcmp(result, "S530") == 0);

  soundex("Johnson", result);
  assert(strcmp(result, "J525") == 0);

  soundex("Williams", result);
  assert(strcmp(result, "W452") == 0);
}

TEST(soundex_similar_names)
{
  char r1[5], r2[5];
  soundex("Robert", r1);
  soundex("Rupert", r2);
  assert(strcmp(r1, r2) == 0);

  soundex("Ashcraft", r1);
  soundex("Ashcroft", r2);
  assert(strcmp(r1, r2) == 0);
}

TEST(soundex_edge_cases)
{
  char result[5];
  soundex("", result);
  assert(strcmp(result, "0000") == 0);

  soundex(NULL, result);
  assert(strcmp(result, "0000") == 0);

  soundex("A", result);
  assert(result[0] == 'A');
  assert(result[4] == '\0');
}

/* ── Safe String ──────────────────────────────────────────────────────────── */

TEST(safe_string_copy)
{
  char dest[10];
  int r = safe_strcpy(dest, sizeof(dest), "Hello");
  assert(strcmp(dest, "Hello") == 0);
  assert(r == 0);

  r = safe_strcpy(dest, sizeof(dest), "VeryLongString");
  assert(strlen(dest) < sizeof(dest));
  assert(r == 1);  /* truncated */
}

TEST(safe_string_copy_null)
{
  assert(safe_strcpy(NULL, 10, "test") == -1);
  assert(safe_strcpy((char *)"", 0, "test") == -1);
}

TEST(safe_string_format)
{
  char buf[32];
  int r = safe_sprintf(buf, sizeof(buf), "hello %s %d", "world", 42);
  assert(r >= 0);
  assert(strcmp(buf, "hello world 42") == 0);
}

TEST(safe_string_format_truncate)
{
  char buf[8];
  int r = safe_sprintf(buf, sizeof(buf), "abcdefghijk");
  assert(r < 0);
}

TEST(safe_string_concat)
{
  char buf[20] = {0};
  safe_strcpy(buf, sizeof(buf), "Hello");
  int r = safe_strcat(buf, sizeof(buf), " World");
  assert(r == 0);
  assert(strcmp(buf, "Hello World") == 0);
}

/* ── Style Check ──────────────────────────────────────────────────────────── */

TEST(style_python_good_names)
{
  assert(check_identifier_style("calculate_total", ID_FUNCTION, "python") == true);
  assert(check_identifier_style("InvoiceProcessor", ID_CLASS, "python") == true);
  assert(check_identifier_style("MAX_RETRIES", ID_CONSTANT, "python") == true);
}

TEST(style_python_bad_names)
{
  /* camelCase is wrong for Python functions */
  assert(check_identifier_style("calculateTotal", ID_FUNCTION, "python") == false);
  /* snake_case is wrong for Python classes */
  assert(check_identifier_style("invoice_processor", ID_CLASS, "python") == false);
}

TEST(style_js_good_names)
{
  assert(check_identifier_style("calculateTotal", ID_FUNCTION, "javascript") == true);
  assert(check_identifier_style("InvoiceProcessor", ID_CLASS, "javascript") == true);
}

TEST(style_go_good_names)
{
  assert(check_identifier_style("readFile", ID_FUNCTION, "go") == true);
  assert(check_identifier_style("ReadFile", ID_FUNCTION, "go") == true);
  /* Go rejects underscores */
  assert(check_identifier_style("read_file", ID_FUNCTION, "go") == false);
}

TEST(style_empty_name)
{
  assert(check_identifier_style("", ID_VARIABLE, "python") == true);
  assert(check_identifier_style(NULL, ID_VARIABLE, "python") == true);
}

/* ── Semantic Check ───────────────────────────────────────────────────────── */

TEST(semantic_good_names)
{
  assert(check_identifier_semantics("user_name") == true);
  assert(check_identifier_semantics("calculate_total") == true);
  assert(check_identifier_semantics("invoice") == true);
}

TEST(semantic_bad_names)
{
  assert(check_identifier_semantics("x") == false);
  assert(check_identifier_semantics("tmp") == false);
  assert(check_identifier_semantics("foo") == false);
  assert(check_identifier_semantics("bar") == false);
  assert(check_identifier_semantics("baz") == false);
}

TEST(semantic_tech_names)
{
  /* Tech abbreviations should pass */
  assert(check_identifier_semantics("buf") == true);
  assert(check_identifier_semantics("cfg") == true);
  assert(check_identifier_semantics("err") == true);
}

/* ── Context Check ────────────────────────────────────────────────────────── */

TEST(context_no_context)
{
  /* When context is NULL, everything is appropriate */
  assert(check_context_appropriateness("anything", NULL) == true);
  assert(check_context_appropriateness("x", NULL) == true);
}

TEST(context_billing_match)
{
  /* Billing terms inside billing scope should pass */
  assert(check_context_appropriateness("payment_amount", "calculate_invoice") == true);
  assert(check_context_appropriateness("total_price", "process_billing") == true);
}

TEST(context_billing_mismatch)
{
  /* Non-billing terms inside billing scope should fail */
  assert(check_context_appropriateness("widget", "calculate_invoice") == false);
  assert(check_context_appropriateness("sprocket", "calculate_payment") == false);
}

TEST(context_non_billing_scope)
{
  /* Non-billing scope: everything should pass */
  assert(check_context_appropriateness("anything", "do_something") == true);
  assert(check_context_appropriateness("x", "main") == true);
}

/* ── Main ─────────────────────────────────────────────────────────────────── */

int main(void)
{
  printf("Running NomenClature unit tests...\n\n");

  run_test_soundex_basic();
  run_test_soundex_similar_names();
  run_test_soundex_edge_cases();
  run_test_safe_string_copy();
  run_test_safe_string_copy_null();
  run_test_safe_string_format();
  run_test_safe_string_format_truncate();
  run_test_safe_string_concat();
  run_test_style_python_good_names();
  run_test_style_python_bad_names();
  run_test_style_js_good_names();
  run_test_style_go_good_names();
  run_test_style_empty_name();
  run_test_semantic_good_names();
  run_test_semantic_bad_names();
  run_test_semantic_tech_names();
  run_test_context_no_context();
  run_test_context_billing_match();
  run_test_context_billing_mismatch();
  run_test_context_non_billing_scope();

  printf("\n%d/%d tests passed\n", tests_passed, tests_run);
  return (tests_run == tests_passed) ? 0 : 1;
}
