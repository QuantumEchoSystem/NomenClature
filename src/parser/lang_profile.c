#include "lang_profile.h"
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

/* ── Python ─────────────────────────────────────────────────────────────── */

static enum IdentifierType
python_classify (TSNode node, const char *src, const LangProfile *lp)
{
  (void)lp;
  TSNode parent = ts_node_parent (node);
  if (ts_node_is_null (parent)) return ID_VARIABLE;
  const char *pt = ts_node_type (parent);
  if (strcmp (pt, "function_definition") == 0) return ID_FUNCTION;
  if (strcmp (pt, "class_definition")    == 0) return ID_CLASS;
  /* heuristic: ALL_CAPS → constant */
  uint32_t s = ts_node_start_byte (node), e = ts_node_end_byte (node);
  for (uint32_t i = s; i < e; i++)
    if (src[i] >= 'a' && src[i] <= 'z') return ID_VARIABLE;
  return ID_CONSTANT;
}

/* ── C ──────────────────────────────────────────────────────────────────── */

static enum IdentifierType
c_classify (TSNode node, const char *src, const LangProfile *lp)
{
  (void)lp;
  TSNode parent = ts_node_parent (node);
  if (ts_node_is_null (parent)) return ID_VARIABLE;
  const char *pt = ts_node_type (parent);
  if (strcmp (pt, "function_declarator") == 0 ||
      strcmp (pt, "function_definition") == 0)  return ID_FUNCTION;
  if (strcmp (pt, "struct_specifier")    == 0 ||
      strcmp (pt, "enum_specifier")      == 0 ||
      strcmp (pt, "union_specifier")     == 0)  return ID_CLASS;
  if (strcmp (pt, "preproc_def")         == 0)  return ID_CONSTANT;
  /* ALL_CAPS heuristic */
  uint32_t s = ts_node_start_byte (node), e = ts_node_end_byte (node);
  for (uint32_t i = s; i < e; i++)
    if (src[i] >= 'a' && src[i] <= 'z') return ID_VARIABLE;
  return ID_CONSTANT;
}

/* ── JavaScript / TypeScript ────────────────────────────────────────────── */

static enum IdentifierType
js_classify (TSNode node, const char *src, const LangProfile *lp)
{
  (void)lp; (void)src;
  TSNode parent = ts_node_parent (node);
  if (ts_node_is_null (parent)) return ID_VARIABLE;
  const char *pt = ts_node_type (parent);
  if (strcmp (pt, "function_declaration")    == 0 ||
      strcmp (pt, "method_definition")        == 0 ||
      strcmp (pt, "arrow_function")           == 0) return ID_FUNCTION;
  if (strcmp (pt, "class_declaration")        == 0 ||
      strcmp (pt, "class")                    == 0) return ID_CLASS;
  return ID_VARIABLE;
}

/* ── PHP ─────────────────────────────────────────────────────────────── */

static enum IdentifierType
php_classify (TSNode node, const char *src, const LangProfile *lp)
{
  (void)lp; (void)src;
  TSNode parent = ts_node_parent (node);
  if (ts_node_is_null (parent)) return ID_VARIABLE;
  const char *pt = ts_node_type (parent);
  if (strcmp (pt, "function_definition") == 0 ||
      strcmp (pt, "function_declaration") == 0) return ID_FUNCTION;
  if (strcmp (pt, "class_declaration") == 0 ||
      strcmp (pt, "class_definition") == 0) return ID_CLASS;
  if (strcmp (pt, "const_declaration") == 0) return ID_CONSTANT;
  return ID_VARIABLE;
}

/* ── Go ─────────────────────────────────────────────────────────────────── */

static enum IdentifierType
go_classify (TSNode node, const char *src, const LangProfile *lp)
{
  (void)lp; (void)src;
  TSNode parent = ts_node_parent (node);
  if (ts_node_is_null (parent)) return ID_VARIABLE;
  const char *pt = ts_node_type (parent);
  if (strcmp (pt, "function_declaration") == 0 ||
      strcmp (pt, "method_declaration")   == 0) return ID_FUNCTION;
  if (strcmp (pt, "type_declaration")     == 0 ||
      strcmp (pt, "type_spec")            == 0) return ID_CLASS;
  return ID_VARIABLE;
}

/* ── Registry ───────────────────────────────────────────────────────────── */

static const LangProfile profiles[] = {
  {
    "python", "python",
    "identifier", "function_definition", "class_definition", NULL,
    python_classify
  },
  {
    "c", "c",
    "identifier", "function_definition", "struct_specifier", "preproc_def",
    c_classify
  },
  {
    "javascript", "javascript",
    "identifier", "function_declaration", "class_declaration", NULL,
    js_classify
  },
  {
    "php", "php",
    "identifier", "function_definition", "class_declaration", "const_declaration",
    php_classify
  },
  {
    "go", "go",
    "identifier", "function_declaration", "type_declaration", NULL,
    go_classify
  },
};
static const int N_PROFILES = (int)(sizeof (profiles) / sizeof (profiles[0]));

const LangProfile *
lang_profile_for (const char *lang_name)
{
  if (!lang_name) return NULL;
  for (int i = 0; i < N_PROFILES; i++)
    if (strcasecmp (lang_name, profiles[i].name) == 0)
      return &profiles[i];
  return NULL;
}

/* extension → language name mapping */
static const struct { const char *ext; const char *lang; } ext_map[] = {
  { ".py",  "python"     },
  { ".c",   "c"          },
  { ".h",   "c"          },
  { ".js",  "javascript" },
  { ".ts",  "javascript" },  /* TS grammar is a superset of JS */
  { ".php", "php"        },
  { ".go",  "go"         },
};

const LangProfile *
lang_profile_from_path (const char *path)
{
  if (!path) return NULL;
  const char *dot = strrchr (path, '.');
  if (!dot) return NULL;
  int n = (int)(sizeof (ext_map) / sizeof (ext_map[0]));
  for (int i = 0; i < n; i++)
    if (strcasecmp (dot, ext_map[i].ext) == 0)
      return lang_profile_for (ext_map[i].lang);
  return NULL;
}
