#include "nomen_core.h"
#include "utils/cli.h"
#include "parser/parse_runner.h"
#include <stdio.h>

int
main (int argc, char **argv)
{
  struct NomenConfig cfg = {NULL, false, false, false, false, false};
  int arg_idx = parse_arguments (&cfg, argc, argv);
  if (arg_idx < 0 || arg_idx >= argc)
    {
      fprintf (stderr, "Error: No input files specified.\n");
      fprintf (stderr, "Usage: nomenclature [OPTIONS] FILE...\n");
      return 1;
    }
  if (cfg.verbose)
    {
      printf ("NomenClature Semantic Linter Started\n");
      printf ("Language: %s\n", cfg.language ? cfg.language : "auto");
    }
  for (int i = arg_idx; i < argc; i++)
    {
      if (run_nomen_parser (&cfg, argv[i]) != 0)
        fprintf (stderr, "Error: Failed to parse %s\n", argv[i]);
    }
  return 0;
}

