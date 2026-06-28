#include "../nomen_core.h"
#include <stdlib.h>

void
nomen_config_cleanup (struct NomenConfig *cfg)
{
  if (cfg && cfg->language)
    {
      free (cfg->language);
      cfg->language = NULL;
    }
}
