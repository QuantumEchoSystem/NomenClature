# Extending NomenClature

## Adding Support for a New Language

### Step 1: Build the Tree-sitter Parser

```bash
cd /tmp
git clone https://github.com/tree-sitter/tree-sitter-LANGUAGE
cd tree-sitter-LANGUAGE
gcc -shared -fPIC -o libtree-sitter-LANGUAGE.so src/parser.c -Isrc
sudo cp libtree-sitter-LANGUAGE.so /usr/local/lib/
```

### Step 2: Create Parser Module

Create `src/parser/parser_LANGUAGE.c`:

```c
#include "parser.h"
#include <string.h>

enum IdentifierType
nomen_LANGUAGE_id_type (TSNode node, const char *src)
{
  const char *type = ts_node_type (node);
  
  /* Classify based on node type */
  if (strcmp (type, "function_declaration") == 0)
    return ID_FUNCTION;
  else if (strcmp (type, "class_declaration") == 0)
    return ID_CLASS;
  else if (strcmp (type, "const_declaration") == 0)
    return ID_CONSTANT;
  else
    return ID_VARIABLE;
}
```

### Step 3: Update Parser Dispatcher

In `src/parser/parser_dispatcher.c`, add to `nomen_load_parser()`:

```c
else if (strcmp (lang, "LANGUAGE") == 0)
  {
    lib = dlopen ("libtree-sitter-LANGUAGE.so", RTLD_NOW);
    /* ... */
  }
```

### Step 4: Add Language Profile

In `src/parser/lang_profile.c`:

```c
void
nomen_get_lang_profile (const char *lang, struct LangProfile *profile)
{
  /* ... */
  else if (strcmp (lang, "LANGUAGE") == 0)
    {
      profile->var_style = STYLE_CAMEL;
      profile->func_style = STYLE_CAMEL;
      profile->class_style = STYLE_PASCAL;
      profile->const_style = STYLE_UPPER;
    }
}
```

### Step 5: Add Tests

Create `tests/fixtures/bad_LANGUAGE.ext`:

```language
// Example with bad naming
class x {
  function DoStuff(a, b) {
    tmp = a + b;
    return tmp;
  }
}
```

Update `tests/run_tests.sh` to test your language.

---

## Adding a New Check Type

### Example: Maximum Identifier Length Check

1. **Create checker**: `src/analyzer/length_check.c`

```c
#include "analyzer.h"
#include "../utils/reporter.h"
#include <string.h>

#define MAX_IDENTIFIER_LENGTH 31

void
check_identifier_length (const char *name, uint32_t line,
                         const char *path)
{
  size_t len = strlen (name);
  if (len > MAX_IDENTIFIER_LENGTH)
    {
      char msg[128];
      snprintf (msg, sizeof (msg),
                "Identifier too long (%zu chars, max %d): %s",
                len, MAX_IDENTIFIER_LENGTH, name);
      report_warning ("length", path, line, msg);
    }
}
```

2. **Declare in header**: `src/analyzer/analyzer.h`

```c
void check_identifier_length (const char *name, uint32_t line,
                              const char *path);
```

3. **Call from dispatcher**: In `src/analyzer/analyzer.c`

```c
void
nomen_analyze_identifier (/* ... */)
{
  check_identifier_style (/* ... */);
  check_identifier_semantics (/* ... */);
  check_identifier_length (name, line, path);  // Add this
}
```

4. **Update Makefile**: Add `src/analyzer/length_check.c` to SRCS

5. **Add test**: Update `tests/run_tests.sh`

---

## Adding a Custom Dictionary

### Example: Domain-Specific Terms

1. **Create word list**: `src/dictionary/dict_domain_data.h`

```c
static const char *const DOMAIN_WORDS[] = {
  "account",
  "billing",
  "invoice",
  "payment",
  "subscription",
  "tenant"
};
static const int DOMAIN_WORD_COUNT = 6;
```

2. **Implement lookup**: `src/dictionary/dict_domain.c`

```c
#include "dictionary.h"
#include "dict_domain_data.h"
#include <string.h>

static int
compare_str (const void *a, const void *b)
{
  return strcmp (*(const char **)a, (const char *)b);
}

bool
dict_domain_lookup (const char *word)
{
  return bsearch (word, DOMAIN_WORDS, DOMAIN_WORD_COUNT,
                  sizeof (char *), compare_str) != NULL;
}
```

3. **Update semantic check**: In `src/analyzer/semantic_check.c`

```c
if (dict_core_lookup (lower) ||
    dict_tech_lookup (lower) ||
    dict_domain_lookup (lower))  // Add this
  {
    recognized = true;
  }
```

---

## Configuration Options

Add to `.nomenclature.toml`:

```toml
[nomenclature]
max-identifier-length = 40
check-phonetics = true
suggest-alternatives = true

[dictionaries]
enable-domain = true
domain-file = "custom_words.txt"
```

Update `src/utils/config_file.c` to parse new options.

---

## Tips for Contributors

- Keep checks fast (< 1ms per identifier)
- Use const data where possible (no heap allocations)
- Write tests for edge cases
- Document new checks in API.md
- Use safe string functions
- Check memory safety with valgrind
