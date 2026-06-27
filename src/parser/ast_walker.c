#include "ast_walker.h"
#include <string.h>
#include <stdlib.h>

void
walk_ast (TSNode node, const char *src, const char *ctx, NomenIdCallback cb, void *data)
{
  if (ts_node_is_null (node)) return;
  const char *type = ts_node_type (node);
  const char *new_ctx = ctx;
  char buf[64] = {0};
  if (strcmp (type, "function_definition") == 0 || strcmp (type, "class_definition") == 0)
    {
      TSNode name_node = ts_node_child_by_field_name (node, "name", 4);
      if (!ts_node_is_null (name_node))
        {
          uint32_t s = ts_node_start_byte (name_node), e = ts_node_end_byte (name_node);
          uint32_t len = (e - s < 63) ? (e - s) : 63;
          memcpy (buf, src + s, len);
          new_ctx = buf;
        }
    }
  if (strcmp (type, "identifier") == 0)
    {
      uint32_t s = ts_node_start_byte (node), e = ts_node_end_byte (node);
      char *name = malloc (e - s + 1);
      if (name)
        {
          memcpy (name, src + s, e - s);
          name[e - s] = '\0';
          TSPoint pt = ts_node_start_point (node);
          cb (name, nomen_python_id_type (node, src), s, e, pt.row + 1, ctx, data);
          free (name);
        }
    }
  uint32_t count = ts_node_child_count (node);
  for (uint32_t i = 0; i < count; i++)
    walk_ast (ts_node_child (node, i), src, new_ctx, cb, data);
}
