#include "ast_walker.h"
#include <string.h>
#include <stdlib.h>

void
walk_ast (TSNode node, const char *src, const char *ctx,
          const LangProfile *lp, NomenIdCallback cb, void *data)
{
  if (ts_node_is_null (node)) return;
  const char *type = ts_node_type (node);
  const char *new_ctx = ctx;
  char buf[128] = {0};

  /* Use language-specific node names when available, fall back to defaults */
  const char *fn_node  = lp && lp->node_function_def ? lp->node_function_def
                                                      : "function_definition";
  const char *cls_node = lp && lp->node_class_def    ? lp->node_class_def
                                                      : "class_definition";
  const char *id_node  = lp && lp->node_identifier   ? lp->node_identifier
                                                      : "identifier";

  /* Track lexical scope: enter function or class definition */
  if (strcmp (type, fn_node) == 0 || strcmp (type, cls_node) == 0)
    {
      TSNode name_node = ts_node_child_by_field_name (node, "name", 4);
      if (!ts_node_is_null (name_node))
        {
          uint32_t s = ts_node_start_byte (name_node);
          uint32_t e = ts_node_end_byte   (name_node);
          uint32_t len = (e - s < 127) ? (e - s) : 127;
          memcpy (buf, src + s, len);
          buf[len] = '\0';
          new_ctx = buf;
        }
    }

  /* Emit callback for every identifier leaf */
  if (strcmp (type, id_node) == 0)
    {
      uint32_t s = ts_node_start_byte (node);
      uint32_t e = ts_node_end_byte   (node);
      char *name = malloc (e - s + 1);
      if (name)
        {
          memcpy (name, src + s, e - s);
          name[e - s] = '\0';
          TSPoint pt = ts_node_start_point (node);
          /* Use language-specific classifier if available */
          enum IdentifierType id_type =
            lp && lp->classify ? lp->classify (node, src, lp)
                               : ID_VARIABLE;
          cb (name, id_type, s, e, pt.row + 1, new_ctx, data);
          free (name);
        }
    }

  uint32_t count = ts_node_child_count (node);
  for (uint32_t i = 0; i < count; i++)
    walk_ast (ts_node_child (node, i), src, new_ctx, lp, cb, data);
}
