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
        "       nomenclature -l LANG -d PATH [-s TERM...] [-dic]\n"
        "\n"
        "Core options:\n"
        "  -l, --language LANG   Force language (python, c, javascript, php, go)\n"
        "  -d, --dir PATH        Input file or directory (repeatable)\n"
        "  -s, --search TERM     Search for specific identifier(s) (repeatable)\n"
        "  -i, --identifier      Show identifier naming convention violations\n"
        "      --dict            Show dictionary classification for identifiers\n"
        "\n"
        "Output options:\n"
        "  -j, --json            Emit machine-readable JSON output\n"
        "      --no-syntax       Skip interpreter syntax check\n"
        "      --no-context      Suppress context-appropriateness warnings\n"
        "      --strict          Exit with code 1 if any warnings were produced\n"
        "  -v, --verbose         Print extra information during analysis\n"
        "  -V, --version         Show version and exit\n"
        "  -h, --help            Show this help and exit\n"
        "\n"
        "Supported languages:\n"
        "  python      Syntax: python3 -m py_compile   Analysis: Tree-sitter AST\n"
        "  php         Syntax: php -l                   Analysis: Pattern fallback\n"
        "  javascript  Syntax: node --check             Analysis: Pattern fallback\n"
        "  c           Syntax: gcc -fsyntax-only        Analysis: Pattern fallback\n"
        "  go          Syntax: go vet                   Analysis: Pattern fallback\n"
        "\n"
        "Examples:\n"
        "  nomenclature -l php -d src/                  Scan PHP directory\n"
        "  nomenclature -l php -d app.php -s sendtoapi  Search for identifier\n"
        "  nomenclature -l php -d app.php -i            Show naming violations\n"
        "  nomenclature -l python -d main.py --dict     Show dictionary info\n"
        "  nomenclature --json -l php -d src/           JSON output for CI\n"
        "  nomenclature src/                            Auto-detect language\n"
        "\n"
        "Configuration:\n"
        "  Place a .nomenclature.toml file in your project root or any\n"
        "  ancestor directory with a [nomenclature] section.\n"
        "\n"
        "Exit codes:\n"
        "  0   No issues found (or warnings only without --strict)\n"
        "  1   Issues found (--strict) or runtime error\n");
}

int
parse_arguments (struct NomenConfig *cfg, int argc, char **argv)
{
  static struct option long_opts[] = {
    {"language",   required_argument, 0, 'l'},
    {"dir",        required_argument, 0, 'd'},
    {"search",     required_argument, 0, 's'},
    {"identifier", no_argument,       0, 'i'},
    {"dict",       no_argument,       0, 0x100},
    {"json",       no_argument,       0, 'j'},
    {"no-syntax",  no_argument,       0, 0x101},
    {"no-context", no_argument,       0, 'n'},
    {"strict",     no_argument,       0, 0x102},
    {"verbose",    no_argument,       0, 'v'},
    {"version",    no_argument,       0, 'V'},
    {"help",       no_argument,       0, 'h'},
    {0, 0, 0, 0}
  };
  int opt;
  while ((opt = getopt_long (argc, argv, "l:d:s:ijvVhn", long_opts, NULL)) != -1)
    {
      switch (opt)
        {
        case 'l':
          if (cfg->language) free (cfg->language);
          cfg->language = strdup (optarg);
          if (!cfg->language)
            { fprintf (stderr, "Error: failed to allocate language string\n"); return -1; }
          break;
        case 'd':
          if (cfg->n_paths < 64)
            {
              cfg->paths[cfg->n_paths] = strdup (optarg);
              if (!cfg->paths[cfg->n_paths])
                { fprintf (stderr, "Error: failed to allocate path string\n"); return -1; }
              cfg->n_paths++;
            }
          break;
        case 's':
          if (cfg->n_search_terms < MAX_SEARCH_TERMS)
            {
              cfg->search_terms[cfg->n_search_terms] = strdup (optarg);
              if (!cfg->search_terms[cfg->n_search_terms])
                { fprintf (stderr, "Error: failed to allocate search term\n"); return -1; }
              cfg->n_search_terms++;
            }
          break;
        case 0x100: cfg->dict_mode = true; break;
        case 'i':   cfg->identifier_mode = true; break;
        case 'j':   cfg->json = true; break;
        case 0x101: cfg->no_syntax = true; break;
        case 'n':   cfg->no_context = true; break;
        case 0x102: cfg->strict = true; break;
        case 'v':   cfg->verbose = true; break;
        case 'V':   puts ("nomenclature 0.4.0"); return -2;
        case 'h':   print_help (); return -2;
        default:    return -1;
        }
    }

  /* Remaining positional args are also paths */
  for (int i = optind; i < argc; i++)
    {
      if (cfg->n_paths < 64)
        {
          cfg->paths[cfg->n_paths] = strdup (argv[i]);
          if (!cfg->paths[cfg->n_paths])
            { fprintf (stderr, "Error: failed to allocate path string\n"); return -1; }
          cfg->n_paths++;
        }
    }

  return 0;
}
