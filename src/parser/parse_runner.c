#include "parse_runner.h"
#include "parser.h"
#include "ast_walker.h"
#include "../utils/file_reader.h"
#include "../analyzer/style_check.h"
#include "../utils/reporter.h"
#include <stdio.h>
#include <stdlib.h>
static void
nomen_analyze_cb (const char *name, enum IdentifierType type, uint32_t start, uint32_t end, uint32_t line, void *data)
{
  (void)start; (void)end;
  if (!check_identifier_style (name, type, "python"))
    {
      char msg[128];
      snprintf (msg, sizeof (msg), "Style violation in '%s'", name);
      report_warning ((const char *)data, line, msg, NULL);
    }
}
int
run_nomen_parser (struct NomenConfig *cfg, const char *path)
{
  size_t len = 0;
  char *src = read_entire_file (path, &len);
  if (!src)
    return -1;
  const TSLanguage *lang = nomen_load_parser ("python");
  if (!lang)
    {
      free (src);
      return -1;
    }
  TSParser *p = ts_parser_new ();
  ts_parser_set_language (p, lang);
  TSTree *tree = ts_parser_parse_string (p, NULL, src, len);
  TSNode root = ts_tree_root_node (tree);
  if (cfg->verbose)
    printf ("Parsing AST for: %s\n", path);
  walk_ast (root, src, nomen_analyze_cb, (void *)path);
  ts_tree_delete (tree);
  ts_parser_delete (p);
  free (src);
  return 0;
}
