#include "parser.h"
#include "../utils/safe_string.h"
#include <dlfcn.h>
#include <stdio.h>
#include <unistd.h>

const TSLanguage *
nomen_load_parser (const char *lang_name)
{
  char lib_path[512];
  char sym_name[128];
  if (safe_sprintf (sym_name, sizeof (sym_name), "tree_sitter_%s", lang_name) < 0)
    return NULL;

  void *handle = NULL;

  /* Try relative to the binary's real path (../lib/ for installed,
     build/lib/ when running from build/bin/) */
  char bin_path[512] = {0};
  ssize_t len = readlink ("/proc/self/exe", bin_path, sizeof (bin_path) - 1);
  if (len > 0)
    {
      bin_path[len] = '\0';
      char *last_slash = NULL;
      for (char *p = bin_path; *p; p++)
        if (*p == '/') last_slash = p;
      if (last_slash)
        {
          *last_slash = '\0';
          /* build/bin/ -> build/lib/ */
          if (safe_sprintf (lib_path, sizeof (lib_path),
                            "%s/../lib/libtree-sitter-%s.so", bin_path, lang_name) >= 0)
            handle = dlopen (lib_path, RTLD_NOW | RTLD_NODELETE);
        }
    }

  /* Try build/lib/ relative to cwd */
  if (!handle)
    {
      if (safe_sprintf (lib_path, sizeof (lib_path),
                        "build/lib/libtree-sitter-%s.so", lang_name) >= 0)
        handle = dlopen (lib_path, RTLD_NOW | RTLD_NODELETE);
    }

  /* Try ./ relative to cwd (for installed or standalone use) */
  if (!handle)
    {
      if (safe_sprintf (lib_path, sizeof (lib_path),
                        "./libtree-sitter-%s.so", lang_name) >= 0)
        handle = dlopen (lib_path, RTLD_NOW | RTLD_NODELETE);
    }

  if (!handle)
    return NULL;

  typedef const TSLanguage *(*LangFunc) (void);
  LangFunc func = (LangFunc) dlsym (handle, sym_name);
  if (!func)
    {
      fprintf (stderr, "Failed to resolve symbol %s\n", sym_name);
      dlclose (handle);
      return NULL;
    }
  const TSLanguage *lang = func ();
  dlclose (handle);
  return lang;
}
