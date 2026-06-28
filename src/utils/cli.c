#include "cli.h"
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int
parse_arguments (struct NomenConfig *cfg, int argc, char **argv)
{
  static struct option long_opts[] = {
    {"language", required_argument, 0, 'l'},
    {"fix", no_argument, 0, 'f'},
    {"json", no_argument, 0, 'j'},
    {"strict", no_argument, 0, 's'},
    {"no-context", no_argument, 0, 'n'},
    {"verbose", no_argument, 0, 'v'},
    {"version", no_argument, 0, 'V'},
    {"help", no_argument, 0, 'h'},
    {0, 0, 0, 0}
  };
  int opt;
  while ((opt = getopt_long (argc, argv, "l:vVhfjsn", long_opts, NULL)) != -1)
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
        case 'f': cfg->fix = true; break;
        case 'j': cfg->json = true; break;
        case 's': cfg->strict = true; break;
        case 'n': cfg->no_context = true; break;
        case 'v': cfg->verbose = true; break;
        case 'V': printf ("nomenclature 0.3.0\n"); return -2;
        case 'h': printf ("Usage: nomenclature [OPTIONS] FILE...\n"); return -2;
        default: return -1;
        }
    }
  return optind;
}
