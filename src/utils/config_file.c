#include "config_file.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>

#define CONFIG_NAME ".nomenclature.toml"

/* Remove trailing newline, carriage-return, and space characters in-place. */
static void
strip_newline (char *s)
{
  size_t l = strlen (s);
  while (l > 0 && (s[l-1] == '\n' || s[l-1] == '\r' || s[l-1] == ' '))
    s[--l] = '\0';
}

/* Apply a single key=value pair from the [nomenclature] section. */
static void
apply_key_value (struct NomenConfig *cfg, const char *key, const char *val)
{
  if (strcmp (key, "language") == 0)
    {
      /* Free previous value if set */
      if (cfg->language)
        free (cfg->language);
      
      /* Strip surrounding double-quotes if present */
      if (val[0] == '"')
        {
          size_t vl = strlen (val);
          cfg->language = strndup (val + 1, vl > 2 ? vl - 2 : 0);
        }
      else
        cfg->language = strdup (val);
      if (!cfg->language)
        fprintf (stderr, "Warning: failed to allocate language string\n");
    }
  else if (strcmp (key, "strict") == 0)
    cfg->strict = (strcmp (val, "true") == 0);
  else if (strcmp (key, "no-context") == 0)
    cfg->no_context = (strcmp (val, "true") == 0);
  else if (strcmp (key, "json") == 0)
    cfg->json = (strcmp (val, "true") == 0);
  else if (strcmp (key, "verbose") == 0)
    cfg->verbose = (strcmp (val, "true") == 0);
  else if (strcmp (key, "fix") == 0)
    cfg->fix = (strcmp (val, "true") == 0);
}

/* Try to open and parse CONFIG_NAME in 'dir'.  Returns 1 on success,
   0 if the file does not exist or cannot be opened. */
static int
try_load (struct NomenConfig *cfg, const char *dir)
{
  size_t len = strlen (dir) + strlen (CONFIG_NAME) + 2;
  char *path = malloc (len);
  if (!path) return 0;
  snprintf (path, len, "%s/%s", dir, CONFIG_NAME);

  FILE *f = fopen (path, "r");
  free (path);
  if (!f) return 0;

  char line[4096];
  bool in_section = false;

  while (fgets (line, sizeof (line), f))
    {
      strip_newline (line);
      if (line[0] == '#' || line[0] == '\0') continue;

      if (line[0] == '[')
        {
          in_section = (strcmp (line, "[nomenclature]") == 0);
          continue;
        }
      if (!in_section) continue;

      char *eq = strchr (line, '=');
      if (!eq) continue;
      *eq = '\0';

      char *key = line;
      char *val = eq + 1;

      /* Trim trailing spaces from key */
      size_t kl = strlen (key);
      while (kl > 0 && key[kl-1] == ' ') key[--kl] = '\0';
      /* Trim leading spaces from key */
      while (*key == ' ') key++;

      /* Trim leading spaces from val */
      while (*val == ' ') val++;

      apply_key_value (cfg, key, val);
    }

  fclose (f);
  return 1;
}

int
load_config_file (struct NomenConfig *cfg, const char *start_dir)
{
  /* We need a mutable copy to walk up the path */
  char dir[4096];
  strncpy (dir, start_dir, sizeof (dir) - 1);
  dir[sizeof (dir) - 1] = '\0';

  while (1)
    {
      if (try_load (cfg, dir)) return 1;

      /* Walk up one directory level */
      char *slash = strrchr (dir, '/');
      if (!slash || slash == dir) break;   /* reached root or relative top */
      *slash = '\0';
    }
  return 0;
}
