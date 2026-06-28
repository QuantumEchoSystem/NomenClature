#include "cli.h"
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void
print_help (void)
{
  puts ("NomenClature — Semantic linter for source code identifiers\n"
        "\n"
        "Usage: nomenclature [OPTIONS] FILE|DIR...\n"
        "\n"
        "Options:\n"
        "  -l, --language LANG   Force language (python, c, javascript, php, go)\n"
        "  -j, --json            Emit machine-readable JSON output\n"
        "  -s, --strict          Exit with code 1 if any warnings were produced\n"
        "  -n, --no-context      Suppress context-appropriateness warnings\n"
        "  -v, --verbose         Print extra information during analysis\n"
        "  -V, --version         Show version and exit\n"
        "  -h, --help            Show this help and exit\n"
        "\n"
        "Supported languages:\n"
        "  python      Full analysis via Tree-sitter AST\n"
        "  javascript  Pattern-based fallback analysis\n"
        "  php         Pattern-based fallback analysis\n"
        "  c           Full analysis via Tree-sitter AST\n"
        "  go          Full analysis via Tree-sitter AST\n"
        "\n"
        "Configuration:\n"
        "  Place a .nomenclature.toml file in your project root or any\n"
        "  ancestor directory with a [nomenclature] section.\n"
        "\n"
        "Exit codes:\n"
        "  0   No issues found (or warnings only without --strict)\n"
        "  1   Issues found (--strict) or runtime error\n"
        "\n"
        "Examples:\n"
        "  nomenclature src/                      Scan a directory\n"
        "  nomenclature --json --strict src/      CI mode\n"
        "  nomenclature -l python file.py         Force language\n"
        "  nomenclature --no-context billing.py   Skip context checks\n");
}

int
parse_arguments (struct NomenConfig *cfg, int argc, char **argv)
{
  static struct option long_opts[] = {
    {"language", required_argument, 0, 'l'},
    {"json", no_argument, 0, 'j'},
    {"strict", no_argument, 0, 's'},
    {"no-context", no_argument, 0, 'n'},
    {"verbose", no_argument, 0, 'v'},
    {"version", no_argument, 0, 'V'},
    {"help", no_argument, 0, 'h'},
    {0, 0, 0, 0}
  };
  int opt;
  while ((opt = getopt_long (argc, argv, "l:vVhjsn", long_opts, NULL)) != -1)
    {
      switch (opt)
        {
        case 'l':
          if (cfg->language)
            free (cfg->language);
          cfg->language = strdup (optarg);
          if (!cfg->language)
            {
              fprintf (stderr, "Error: failed to allocate language string\n");
              return -1;
            }
          break;
        case 'j': cfg->json = true; break;
        case 's': cfg->strict = true; break;
        case 'n': cfg->no_context = true; break;
        case 'v': cfg->verbose = true; break;
        case 'V': puts ("nomenclature 0.4.0"); return -2;
        case 'h': print_help (); return -2;
        default: return -1;
        }
    }
  return optind;
}
