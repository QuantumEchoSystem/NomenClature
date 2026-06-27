#include "parse_runner.h"
#include "parser.h"
#include "ast_walker.h"
#include "../utils/file_reader.h"
#include "../analyzer/analyzer.h"
#include <stdlib.h>
#include <stdio.h>

typedef struct
{
  const char *path;
} CbData;

static void
cb (const char *n, enum IdentifierType t, uint32_t s, uint32_t e, uint32_t ln,
    const char *ctx, void *d)
{
  (void)s; (void)e;
  const CbData *cbd = (const CbData *)d;
  nomen_analyze_identifier (n, t, ln, cbd->path, ctx);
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
  CbData cbd = { .path = path };
  walk_ast (root, src, NULL, cb, (void *)&cbd);
  ts_tree_delete (tree);
  ts_parser_delete (p);
  free (src);
  return 0;
}
