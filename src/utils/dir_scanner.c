#include "dir_scanner.h"
#include "../parser/parse_runner.h"
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_DEPTH 64

static const char *supported_exts[] = {
  ".py", ".c", ".h", ".js", ".ts", ".go", ".php", NULL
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
do_scan (struct NomenConfig *cfg, const char *dirpath, int *count, int depth)
{
  if (depth >= MAX_DEPTH)
    {
      fprintf (stderr, "Warning: max directory depth reached at %s\n", dirpath);
      return 0;
    }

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

      /* Use lstat to detect symlinks and avoid infinite loops */
      struct stat st;
      if (lstat (fullpath, &st) != 0)
        {
          free (fullpath);
          continue;
        }

      if (S_ISLNK (st.st_mode))
        {
          /* Skip symbolic links entirely to prevent cycles */
          free (fullpath);
          continue;
        }

      if (S_ISDIR (st.st_mode))
        {
          /* Recurse into subdirectory */
          if (do_scan (cfg, fullpath, count, depth + 1) < 0)
            {
              free (fullpath);
              closedir (d);
              return -1;
            }
        }
      else if (S_ISREG (st.st_mode) && has_supported_ext (ent->d_name))
        {
          if (run_nomen_parser (cfg, fullpath) != 0)
            fprintf (stderr, "Warning: failed to parse %s\n", fullpath);
          else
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
  if (do_scan (cfg, dirpath, &count, 0) < 0) return -1;
  return count;
}
