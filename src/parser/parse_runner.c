#include "parse_runner.h"
#include "parser.h"
#include "ast_walker.h"
#include "lang_profile.h"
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
      free (src);
      return -1;
    }
  TSParser *p = ts_parser_new ();
  ts_parser_set_language (p, lang);
  TSTree *tree = ts_parser_parse_string (p, NULL, src, len);
  TSNode root = ts_tree_root_node (tree);
  if (cfg->verbose)
    printf ("Parsing AST for: %s (%s)\n", path, lp->name);
  CbData cbd = { .path = path };
  walk_ast (root, src, NULL, lp, cb, (void *)&cbd);
  ts_tree_delete (tree);
  ts_parser_delete (p);
  free (src);
  return 0;
}
