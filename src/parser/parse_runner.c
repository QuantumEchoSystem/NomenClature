#include "parse_runner.h"
#include "parser.h"
#include "ast_walker.h"
#include "lang_profile.h"
#include "../utils/file_reader.h"
#include "../analyzer/analyzer.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct
{
  const char *path;
  const char *lang;
  bool no_context;
} CbData;

static void
cb (const char *n, enum IdentifierType t, uint32_t s, uint32_t e, uint32_t ln,
    const char *ctx, void *d)
{
  (void)s; (void)e;
  const CbData *cbd = (const CbData *)d;
  nomen_analyze_identifier (n, t, ln, cbd->path, ctx, cbd->lang, cbd->no_context);
}

static bool
extract_identifier_after_keyword (const char *line, const char *keyword,
                                  char *buf, size_t buf_size)
{
  const char *pos = strstr (line, keyword);
  if (!pos)
    return false;
  pos += strlen (keyword);
  while (*pos && isspace ((unsigned char)*pos))
    pos++;
  if (!*pos || (!isalpha ((unsigned char)*pos) && *pos != '_'))
    return false;
  size_t i = 0;
  while (*pos && (isalnum ((unsigned char)*pos) || *pos == '_'))
    {
      if (i + 1 < buf_size)
        buf[i++] = *pos;
      pos++;
    }
  if (i == 0)
    return false;
  if (i < buf_size)
    buf[i] = '\0';
  return true;
}

static bool
extract_variable_identifier (const char *line, char *buf, size_t buf_size)
{
  const char *pos = strchr (line, '$');
  if (!pos)
    return false;
  pos++;
  if (!*pos || (!isalpha ((unsigned char)*pos) && *pos != '_'))
    return false;
  size_t i = 0;
  while (*pos && (isalnum ((unsigned char)*pos) || *pos == '_'))
    {
      if (i + 1 < buf_size)
        buf[i++] = *pos;
      pos++;
    }
  if (i == 0)
    return false;
  if (i < buf_size)
    buf[i] = '\0';
  return true;
}

static void
run_fallback_scan (const char *src, size_t len, const char *path,
                   const LangProfile *lp, bool no_context)
{
  const char *cursor = src;
  const char *end = src + len;
  uint32_t line_no = 1;

  while (cursor < end)
    {
      const char *line_end = memchr (cursor, '\n', (size_t)(end - cursor));
      size_t line_len = line_end ? (size_t)(line_end - cursor) : (size_t)(end - cursor);
      char line_buf[1024];
      if (line_len >= sizeof (line_buf))
        line_len = sizeof (line_buf) - 1;
      memcpy (line_buf, cursor, line_len);
      line_buf[line_len] = '\0';

      char ident[128];
      if (strcmp (lp->name, "python") == 0)
        {
          if (extract_identifier_after_keyword (line_buf, "def ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_FUNCTION, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "class ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_CLASS, line_no, path, NULL, lp->name, no_context);
        }
      else if (strcmp (lp->name, "javascript") == 0)
        {
          if (extract_identifier_after_keyword (line_buf, "function ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_FUNCTION, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "class ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_CLASS, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "const ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_VARIABLE, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "let ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_VARIABLE, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "var ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_VARIABLE, line_no, path, NULL, lp->name, no_context);
        }
      else if (strcmp (lp->name, "php") == 0)
        {
          if (extract_identifier_after_keyword (line_buf, "function ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_FUNCTION, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "class ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_CLASS, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "const ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_CONSTANT, line_no, path, NULL, lp->name, no_context);
          if (extract_variable_identifier (line_buf, ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_VARIABLE, line_no, path, NULL, lp->name, no_context);
        }
      else if (strcmp (lp->name, "c") == 0)
        {
          /* C: look for type + identifier patterns */
          if (extract_identifier_after_keyword (line_buf, "struct ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_CLASS, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "enum ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_CLASS, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "typedef struct ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_CLASS, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "#define ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_CONSTANT, line_no, path, NULL, lp->name, no_context);
        }
      else if (strcmp (lp->name, "go") == 0)
        {
          if (extract_identifier_after_keyword (line_buf, "func ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_FUNCTION, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "type ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_CLASS, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "var ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_VARIABLE, line_no, path, NULL, lp->name, no_context);
          if (extract_identifier_after_keyword (line_buf, "const ", ident, sizeof (ident)))
            nomen_analyze_identifier (ident, ID_CONSTANT, line_no, path, NULL, lp->name, no_context);
        }

      line_no++;
      cursor = line_end ? line_end + 1 : end;
    }
}

int
run_nomen_parser (struct NomenConfig *cfg, const char *path)
{
  /* Resolve the language profile: explicit --language override wins,
     otherwise detect it from the file extension. */
  const LangProfile *lp = cfg->language ? lang_profile_for (cfg->language)
                                        : lang_profile_from_path (path);
  if (!lp)
    {
      fprintf (stderr, "Error: Unsupported language for %s\n", path);
      return -1;
    }

  size_t len = 0;
  char *src = read_entire_file (path, &len);
  if (!src)
    return -1;
  const TSLanguage *lang = nomen_load_parser (lp->lib_name);
  if (!lang)
    {
      /* All languages can use fallback when tree-sitter library is missing */
      if (cfg->verbose)
        printf ("Using fallback parser for: %s (%s)\n", path, lp->name);
      run_fallback_scan (src, len, path, lp, cfg->no_context);
      free (src);
      return 0;
    }
  TSParser *p = ts_parser_new ();
  if (!p)
    {
      free (src);
      return -1;
    }
  ts_parser_set_language (p, lang);
  TSTree *tree = ts_parser_parse_string (p, NULL, src, len);
  if (!tree)
    {
      ts_parser_delete (p);
      free (src);
      return -1;
    }
  TSNode root = ts_tree_root_node (tree);
  if (cfg->verbose)
    printf ("Parsing AST for: %s (%s)\n", path, lp->name);
  CbData cbd = { .path = path, .lang = lp->name, .no_context = cfg->no_context };
  walk_ast (root, src, NULL, lp, cb, (void *)&cbd);
  ts_tree_delete (tree);
  ts_parser_delete (p);
  free (src);
  return 0;
}
