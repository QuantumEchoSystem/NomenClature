#ifndef NOMEN_SYNTAX_CHECK_H
#define NOMEN_SYNTAX_CHECK_H

#include <stdbool.h>

/* Result of a syntax check via the language's own interpreter */
typedef struct SyntaxResult {
  bool passed;          /* true if syntax is clean */
  char message[1024];   /* error message or "Syntax OK" */
} SyntaxResult;

/* Run the language's own syntax checker on the given file.
   Supported: php (-l), python (-m py_compile), node (--check), go (build)
   Returns a SyntaxResult with pass/fail and any error output. */
SyntaxResult check_syntax (const char *lang, const char *filepath);

#endif
