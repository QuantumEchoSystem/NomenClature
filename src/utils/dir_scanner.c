#include "dir_scanner.h"
#include "../parser/parse_runner.h"
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static const char *supported_exts[] = {
  ".py", ".c", ".h", ".js", ".ts", ".go", NULL
};

static int
has_supported_ext (const char *name)
{
  size_t nlen = strlen (name);
  for (int i = 0; supported_exts[i]; i++)
    {
      size_t elen = strlen (supported_exts[i]);
      if (nlen > elen && strcmp (name + nlen - elen, supported_exts[i]) == 0)
        return 1;
    }
  return 0;
}

int
path_type (const char *path)
{
  struct stat st;
  if (stat (path, &st) != 0) return -1;
  if (S_ISREG (st.st_mode)) return 1;
  if (S_ISDIR (st.st_mode)) return 0;
  return -1;
}

static int
do_scan (struct NomenConfig *cfg, const char *dirpath, int *count)
{
  DIR *d = opendir (dirpath);
  if (!d) { perror (dirpath); return -1; }

  struct dirent *ent;
  while ((ent = readdir (d)) != NULL)
    {
      /* Skip hidden entries, "." and ".." */
      if (ent->d_name[0] == '.') continue;

      /* Build full path */
      size_t plen = strlen (dirpath) + strlen (ent->d_name) + 2;
      char *fullpath = malloc (plen);
      if (!fullpath) { closedir (d); return -1; }
      snprintf (fullpath, plen, "%s/%s", dirpath, ent->d_name);

      int pt = path_type (fullpath);
      if (pt == 0)
        {
          /* Recurse into subdirectory */
          if (do_scan (cfg, fullpath, count) < 0)
            {
              free (fullpath);
              closedir (d);
              return -1;
            }
        }
      else if (pt == 1 && has_supported_ext (ent->d_name))
        {
          if (run_nomen_parser (cfg, fullpath) == 0)
            (*count)++;
        }
      free (fullpath);
    }
  closedir (d);
  return 0;
}

int
scan_directory (struct NomenConfig *cfg, const char *dirpath)
{
  int count = 0;
  if (do_scan (cfg, dirpath, &count) < 0) return -1;
  return count;
}
