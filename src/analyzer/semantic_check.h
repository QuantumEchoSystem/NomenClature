#ifndef NOMEN_SEMANTIC_CHECK_H
#define NOMEN_SEMANTIC_CHECK_H

#include <stdbool.h>

/* Returns true if the identifier consists of meaningful dictionary words */
bool check_identifier_semantics (const char *name);

#endif
