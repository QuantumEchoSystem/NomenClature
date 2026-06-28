#include "dir_scanner.h"
#include "../parser/parse_runner.h"
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_DEPTH 64

/* Map language name to file extensions */
static const char *
get_ext_for_lang (const char *lang)
{
  if (!lang) return NULL;
  if (strcmp (lang, "python") == 0) return ".py";
  if (strcmp (lang, "c") == 0) return ".c";  /* also .h handled separately */
  if (strcmp (lang, "javascript") == 0) return ".js";
  if (strcmp (lang, "php") == 0) return ".php";
  if (strcmp (lang, "go") == 0) return ".go";
  return NULL;
}

static const char *supported_exts[] = {
  ".py", ".c", ".h", ".js", ".ts", ".go", ".php", NULL
};

static int
has_supported_ext (const char *name, const char *filter_lang)
{
  /* If language filter is active, only match that language's extensions */
  if (filter_lang)
    {
      const char *ext = get_ext_for_lang (filter_lang);
      if (ext)
        {
          size_t nlen = strlen (name);
          size_t elen = strlen (ext);
          if (nlen > elen && strcmp (name + nlen - elen, ext) == 0)
            return 1;
          /* For C, also match .h files */
          if (strcmp (filter_lang, "c") == 0)
            {
              size_t hlen = 2;  /* ".h" */
              if (nlen > hlen && strcmp (name + nlen - hlen, ".h") == 0)
                return 1;
            }
          return 0;
        }
    }

  /* No filter: match all supported extensions */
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
do_scan_cb (struct NomenConfig *cfg, const char *dirpath, int *count, int depth,
            FileCallback cb, void *userdata)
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
      size_t dlen = strlen (dirpath);
      /* Remove trailing slash from dirpath if present */
      while (dlen > 1 && dirpath[dlen - 1] == '/') dlen--;
      size_t plen = dlen + 1 + strlen (ent->d_name) + 1;
      char *fullpath = malloc (plen);
      if (!fullpath) { closedir (d); return -1; }
      snprintf (fullpath, plen, "%.*s/%s", (int)dlen, dirpath, ent->d_name);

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
          if (do_scan_cb (cfg, fullpath, count, depth + 1, cb, userdata) < 0)
            {
              free (fullpath);
              closedir (d);
              return -1;
            }
        }
      else if (S_ISREG (st.st_mode) && has_supported_ext (ent->d_name, cfg->language))
        {
          if (cb)
            cb (cfg, fullpath, userdata);
          (*count)++;
        }
      free (fullpath);
    }
  closedir (d);
  return 0;
}

static void
default_parser_cb (struct NomenConfig *cfg, const char *filepath, void *userdata)
{
  (void)userdata;
  if (run_nomen_parser (cfg, filepath) != 0)
    fprintf (stderr, "Warning: failed to parse %s\n", filepath);
}

int
scan_directory (struct NomenConfig *cfg, const char *dirpath)
{
  int count = 0;
  if (do_scan_cb (cfg, dirpath, &count, 0, default_parser_cb, NULL) < 0) return -1;
  return count;
}

int
scan_directory_cb (struct NomenConfig *cfg, const char *dirpath,
                   FileCallback cb, void *userdata)
{
  int count = 0;
  if (do_scan_cb (cfg, dirpath, &count, 0, cb, userdata) < 0) return -1;
  return count;
}
