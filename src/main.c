#include "nomen_core.h"
#include "utils/cli.h"
#include "utils/reporter.h"
#include "utils/dir_scanner.h"
#include "utils/config_file.h"
#include "parser/parse_runner.h"
#include <stdio.h>

int
main (int argc, char **argv)
{
  struct NomenConfig cfg = {
    .language    = NULL,
    .fix         = false,
    .json        = false,
    .strict      = false,
    .no_context  = false,
    .verbose     = false
  };

  /* Load config file first so CLI flags can override it */
  load_config_file (&cfg, ".");

  int arg_idx = parse_arguments (&cfg, argc, argv);
  if (arg_idx == -2)
    {
      nomen_config_cleanup (&cfg);
      return 0;
    }
  if (arg_idx < 0 || arg_idx >= argc)
    {
      fprintf (stderr, "Error: No input files or directories specified.\n");
      fprintf (stderr, "Usage: nomenclature [OPTIONS] FILE|DIR...\n");
      nomen_config_cleanup (&cfg);
      return 1;
    }

  if (cfg.fix)
    fprintf (stderr, "Warning: --fix is not yet implemented; running in check-only mode.\n");

  /* false = don't force color (auto-detects tty) */
  reporter_init (cfg.json, false);

  if (cfg.verbose)
    {
      printf ("NomenClature Semantic Linter v0.3.0\n");
      printf ("Language: %s\n", cfg.language ? cfg.language : "auto");
    }

  int exit_code = 0;
  for (int i = arg_idx; i < argc; i++)
    {
      int pt = path_type (argv[i]);
      if (pt == 1)
        {
          /* Regular file */
          if (run_nomen_parser (&cfg, argv[i]) != 0)
            {
              fprintf (stderr, "Error: Failed to parse %s\n", argv[i]);
              exit_code = 1;
            }
        }
      else if (pt == 0)
        {
          /* Directory — recurse */
          int n = scan_directory (&cfg, argv[i]);
          if (n < 0)
            {
              fprintf (stderr, "Error: Failed to scan directory %s\n", argv[i]);
              exit_code = 1;
            }
          else if (cfg.verbose)
            printf ("Scanned %d file(s) in %s\n", n, argv[i]);
        }
      else
        {
          fprintf (stderr, "Error: %s is not a file or directory\n", argv[i]);
          exit_code = 1;
        }
    }

  reporter_finish ();

  if (cfg.strict && reporter_warning_count () > 0)
    exit_code = 1;

  nomen_config_cleanup (&cfg);

  return exit_code;
}
