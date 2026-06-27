#ifndef NOMEN_ANALYZER_H
#define NOMEN_ANALYZER_H

#include "../parser/parser.h"

/* High-level analysis function for identifiers */
void nomen_analyze_identifier (const char *name, enum IdentifierType type, uint32_t line, const char *path);

#endif
