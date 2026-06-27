#include "ast_walker.h"
#include <string.h>
#include <stdlib.h>

void
walk_ast (TSNode node, const char *src, NomenIdCallback cb, void *data)
{
  if (ts_node_is_null (node))
    return;
  const char *type = ts_node_type (node);
  if (strcmp (type, "identifier") == 0)
    {
      uint32_t start = ts_node_start_byte (node);
      uint32_t end = ts_node_end_byte (node);
      uint32_t len = end - start;
      char *name = malloc (len + 1);
      if (name)
        {
          memcpy (name, src + start, len);
          name[len] = '\0';
          TSPoint pt = ts_node_start_point (node);
          cb (name, nomen_python_id_type (node, src), start, end, pt.row + 1, data);
          free (name);
        }
    }
  uint32_t count = ts_node_child_count (node);
  for (uint32_t i = 0; i < count; i++)
    walk_ast (ts_node_child (node, i), src, cb, data);
}
