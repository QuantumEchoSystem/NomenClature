#ifndef NOMEN_STYLE_CHECK_H
#define NOMEN_STYLE_CHECK_H

#include "../parser/parser.h"

/* Returns true if the identifier matches the expected style for the language */
bool check_identifier_style (const char *name, enum IdentifierType type, const char *lang);

#endif
