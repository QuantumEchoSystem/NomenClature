#ifndef NOMEN_CORE_H
#define NOMEN_CORE_H

#include <stdbool.h>
#include <stddef.h>

/* Maximum search terms */
#define MAX_SEARCH_TERMS 16

/* Global configuration structure for NomenClature */
struct NomenConfig {
  char *language;
  char *paths[64];         /* input files or directories */
  int  n_paths;
  char *search_terms[MAX_SEARCH_TERMS];  /* -s search terms */
  int  n_search_terms;
  bool dict_mode;          /* --dict: show dictionary classification */
  bool identifier_mode;    /* -i: show identifier naming violations */
  bool json;
  bool strict;
  bool no_context;
  bool no_syntax;          /* skip syntax check */
  bool verbose;
};

/* Cleanup function for configuration */
void nomen_config_cleanup(struct NomenConfig *cfg);

#endif
