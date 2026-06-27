#ifndef NOMEN_PARSER_H
#define NOMEN_PARSER_H

#include "../nomen_core.h"
#include <tree_sitter/api.h>

enum IdentifierType {
  ID_VARIABLE,
  ID_FUNCTION,
  ID_CLASS,
  ID_CONSTANT
};

const TSLanguage *nomen_load_parser (const char *lang_name);
enum IdentifierType nomen_python_id_type (TSNode node, const char *src);

#endif
