#include "../nomen_core.h"
#include <stdlib.h>

void
nomen_config_cleanup (struct NomenConfig *cfg)
{
  if (!cfg) return;

  if (cfg->language)
    {
      free (cfg->language);
      cfg->language = NULL;
    }

  for (int i = 0; i < cfg->n_paths; i++)
    {
      if (cfg->paths[i])
        free (cfg->paths[i]);
      cfg->paths[i] = NULL;
    }
  cfg->n_paths = 0;

  for (int i = 0; i < cfg->n_search_terms; i++)
    {
      if (cfg->search_terms[i])
        free (cfg->search_terms[i]);
      cfg->search_terms[i] = NULL;
    }
  cfg->n_search_terms = 0;
}
