#include "parser.h"
#include <string.h>

enum IdentifierType
nomen_python_id_type (TSNode node, const char *src)
{
  TSNode parent = ts_node_parent (node);
  if (ts_node_is_null (parent))
    return ID_VARIABLE;
  const char *p_type = ts_node_type (parent);
  if (strcmp (p_type, "function_definition") == 0)
    return ID_FUNCTION;
  if (strcmp (p_type, "class_definition") == 0)
    return ID_CLASS;
  uint32_t start = ts_node_start_byte (node);
  uint32_t end = ts_node_end_byte (node);
  bool is_const = true;
  for (uint32_t i = start; i < end; i++)
    {
      if (src[i] >= 'a' && src[i] <= 'z')
        is_const = false;
    }
  return is_const ? ID_CONSTANT : ID_VARIABLE;
}
