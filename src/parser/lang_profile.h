#ifndef NOMEN_LANG_PROFILE_H
#define NOMEN_LANG_PROFILE_H

#include "parser.h"

/* Language profile: everything language-specific in one place. */
typedef struct LangProfile
{
  const char *name;           /* "python", "c", "javascript", "go" */
  const char *lib_name;       /* dlopen name fragment, e.g. "python" */
  /* node type strings used by this language's tree-sitter grammar */
  const char *node_identifier;          /* leaf identifier node type */
  const char *node_function_def;        /* function definition node  */
  const char *node_class_def;           /* class / struct node       */
  const char *node_const;               /* constant / macro node     */
  /* id-type classifier (language-specific) */
  enum IdentifierType (*classify) (TSNode node, const char *src,
                                   const struct LangProfile *lp);
  /* style checker (language-specific rules) */
  bool (*check_style) (const char *name, enum IdentifierType type);
} LangProfile;

/* Look up the profile for a language name (case-insensitive).
   Returns NULL if unknown. */
const LangProfile *lang_profile_for (const char *lang_name);

/* Detect language from file extension.
   Returns NULL if extension is not recognised. */
const LangProfile *lang_profile_from_path (const char *path);

#endif
