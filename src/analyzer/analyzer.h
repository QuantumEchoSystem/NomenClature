#ifndef NOMEN_ANALYZER_H
#define NOMEN_ANALYZER_H

#include "../parser/parser.h"

/* High-level analysis function for identifiers.
   ctx: enclosing function or class name (may be NULL at file scope). */
void nomen_analyze_identifier (const char *name, enum IdentifierType type, uint32_t line, const char *path, const char *ctx);

#endif
