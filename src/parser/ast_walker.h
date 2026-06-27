#ifndef NOMEN_AST_WALKER_H
#define NOMEN_AST_WALKER_H

#include "parser.h"
#include "lang_profile.h"

typedef void (*NomenIdCallback) (const char *name, enum IdentifierType type,
                                 uint32_t start, uint32_t end, uint32_t line,
                                 const char *ctx, void *data);

void walk_ast (TSNode node, const char *src, const char *ctx,
               const LangProfile *lp, NomenIdCallback callback, void *data);

#endif
