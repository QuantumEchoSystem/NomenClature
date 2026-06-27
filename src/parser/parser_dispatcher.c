#include "parser.h"
#include "../utils/safe_string.h"
#include <dlfcn.h>
#include <stdio.h>

const TSLanguage *
nomen_load_parser (const char *lang_name)
{
  char lib_path[256];
  char sym_name[128];
  if (safe_sprintf (lib_path, sizeof (lib_path), "./libtree-sitter-%s.so", lang_name) < 0)
    return NULL;
  if (safe_sprintf (sym_name, sizeof (sym_name), "tree_sitter_%s", lang_name) < 0)
    return NULL;
  void *handle = dlopen (lib_path, RTLD_NOW);
  if (!handle)
    {
      fprintf (stderr, "Failed to load library %s: %s\n", lib_path, dlerror ());
      return NULL;
    }
  typedef const TSLanguage *(*LangFunc) (void);
  LangFunc func = (LangFunc) dlsym (handle, sym_name);
  if (!func)
    {
      fprintf (stderr, "Failed to resolve symbol %s\n", sym_name);
      dlclose (handle);
      return NULL;
    }
  return func ();
}
