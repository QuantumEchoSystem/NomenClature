#include "nomen_core.h"
#include "utils/cli.h"
#include "utils/reporter.h"
#include "utils/dir_scanner.h"
#include "utils/config_file.h"
#include "utils/file_reader.h"
#include "parser/parse_runner.h"
#include "parser/parser.h"
#include "analyzer/syntax_check.h"
#include "analyzer/semantic_check.h"
#include "analyzer/style_check.h"
#include "dictionary/dictionary.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>

/* ── ANSI Colors ──────────────────────────────────────────────────────────── */
#define COL_GREEN  "\033[32m"
#define COL_WHITE  "\033[97m"
#define COL_BLUE   "\033[34m"
#define COL_ORANGE "\033[33m"
#define COL_GRAY   "\033[90m"
#define COL_RED    "\033[31m"
#define COL_CYAN   "\033[36m"
#define COL_BOLD   "\033[1m"
#define COL_RESET  "\033[0m"

static bool g_color = false;

/* ── Language auto-detect ─────────────────────────────────────────────────── */

static const char *
detect_lang (const char *path)
{
  const char *dot = strrchr (path, '.');
  if (!dot) return NULL;
  if (strcasecmp (dot, ".py") == 0) return "python";
  if (strcasecmp (dot, ".js") == 0 || strcasecmp (dot, ".ts") == 0) return "javascript";
  if (strcasecmp (dot, ".php") == 0) return "php";
  if (strcasecmp (dot, ".c") == 0 || strcasecmp (dot, ".h") == 0) return "c";
  if (strcasecmp (dot, ".go") == 0) return "go";
  return NULL;
}

static const char *
get_lang (struct NomenConfig *cfg, const char *path)
{
  return cfg->language ? cfg->language : detect_lang (path);
}

/* ── Dictionary lookup helper ─────────────────────────────────────────────── */

static const char *
word_origin (const char *word)
{
  if (in_core_dict (word)) return "core";
  if (in_tech_dict (word)) return "tech";
  if (in_anti_dict (word)) return "anti-pattern";
  return "unknown";
}

/* ── Identifier splitter ──────────────────────────────────────────────────── */

typedef struct { char word[64]; int start; int end; } SplitWord;

static int
split_identifier (const char *name, SplitWord *words, int max_words)
{
  int len = strlen (name), start = 0, count = 0;
  for (int i = 0; i <= len && count < max_words; i++)
    {
      bool trans = (i > start && islower ((unsigned char)name[i - 1]) && isupper ((unsigned char)name[i]));
      bool bound = (name[i] == '_' || isdigit ((unsigned char)name[i]) || name[i] == '\0' || trans);
      if (bound)
        {
          if (i > start)
            {
              int w_len = i - start;
              if (w_len > 63) w_len = 63;
              for (int k = 0; k < w_len; k++)
                words[count].word[k] = tolower ((unsigned char)name[start + k]);
              words[count].word[w_len] = '\0';
              words[count].start = start;
              words[count].end = i;
              count++;
            }
          start = trans ? i : (i + 1);
        }
    }
  return count;
}

/* ── Search: find identifiers matching a term in source ───────────────────── */

static void
search_in_file (const char *path, const char *src, size_t len,
                const char **terms, int n_terms)
{
  const char *cursor = src;
  const char *end = src + len;
  uint32_t line_no = 1;

  while (cursor < end)
    {
      const char *line_end = memchr (cursor, '\n', (size_t)(end - cursor));
      size_t line_len = line_end ? (size_t)(line_end - cursor) : (size_t)(end - cursor);
      char line_buf[4096];
      if (line_len >= sizeof (line_buf))
        line_len = sizeof (line_buf) - 1;
      memcpy (line_buf, cursor, line_len);
      line_buf[line_len] = '\0';

      for (int t = 0; t < n_terms; t++)
        {
          size_t tlen = strlen (terms[t]);
          for (size_t i = 0; i + tlen <= line_len; i++)
            {
              bool match = true;
              for (size_t k = 0; k < tlen; k++)
                {
                  if (tolower ((unsigned char)line_buf[i + k]) != tolower ((unsigned char)terms[t][k]))
                    { match = false; break; }
                }
              if (match)
                {
                  if (g_color)
                    printf (COL_WHITE "%s" COL_RESET ":" COL_BLUE "%u" COL_RESET ": ", path, line_no);
                  else
                    printf ("%s:%u: ", path, line_no);
                  if (g_color)
                    printf ("%.*s" COL_ORANGE COL_BOLD "%.*s" COL_RESET "%s\n",
                            (int)i, line_buf, (int)tlen, line_buf + i, line_buf + i + tlen);
                  else
                    printf ("%s\n", line_buf);
                  break;
                }
            }
        }

      line_no++;
      cursor = line_end ? line_end + 1 : end;
    }
}

/* ── Dictionary mode: show word classification ────────────────────────────── */

static void
show_dict_info (const char *path, const char *src, size_t len)
{
  const char *cursor = src;
  const char *end = src + len;
  uint32_t line_no = 1;

  while (cursor < end)
    {
      const char *line_end = memchr (cursor, '\n', (size_t)(end - cursor));
      size_t line_len = line_end ? (size_t)(line_end - cursor) : (size_t)(end - cursor);
      char line_buf[4096];
      if (line_len >= sizeof (line_buf))
        line_len = sizeof (line_buf) - 1;
      memcpy (line_buf, cursor, line_len);
      line_buf[line_len] = '\0';

      for (size_t i = 0; i < line_len; )
        {
          while (i < line_len && !isalpha ((unsigned char)line_buf[i]) && line_buf[i] != '_')
            i++;
          if (i >= line_len) break;

          size_t id_start = i;
          while (i < line_len && (isalnum ((unsigned char)line_buf[i]) || line_buf[i] == '_'))
            i++;
          size_t id_len = i - id_start;
          if (id_len < 2) continue;

          char ident[256];
          if (id_len >= sizeof (ident)) id_len = sizeof (ident) - 1;
          memcpy (ident, line_buf + id_start, id_len);
          ident[id_len] = '\0';

          SplitWord words[16];
          int n_words = split_identifier (ident, words, 16);

          for (int w = 0; w < n_words; w++)
            {
              const char *origin = word_origin (words[w].word);
              if (strcmp (origin, "unknown") != 0)
                {
                  if (g_color)
                    printf (COL_WHITE "%s" COL_RESET ":" COL_BLUE "%u" COL_RESET "  "
                            COL_CYAN "%-20s" COL_RESET " → " COL_GREEN "[%s]" COL_RESET "\n",
                            path, line_no, words[w].word, origin);
                  else
                    printf ("%s:%u  %-20s → [%s]\n", path, line_no, words[w].word, origin);
                }
            }
        }

      line_no++;
      cursor = line_end ? line_end + 1 : end;
    }
}


/* ── Check if a word is a language keyword ────────────────────────────────── */

static bool
is_keyword (const char *w)
{
  static const char *kw[] = {
    "abstract", "and", "args", "array", "as", "assert", "async", "await",
    "base", "bool", "break", "byte", "case", "catch", "char", "class",
    "cls", "const", "continue", "def", "default", "del", "die", "do",
    "double", "echo", "else", "enum", "except", "exec", "exit", "extends",
    "false", "False", "final", "finally", "float", "fn", "for", "from", "func",
    "function", "global", "go", "goto", "if", "implements", "import",
    "in", "include", "instanceof", "int", "interface", "is", "lambda",
    "let", "long", "loop", "match", "mod", "move", "namespace", "new",
    "nil", "none", "None", "not", "null", "object", "of", "once", "or", "package",
    "pass", "print", "private", "protected", "pub", "public", "raise",
    "readonly", "ref", "require", "return", "sealed", "self", "short",
    "static", "string", "struct", "super", "switch", "this", "throw",
    "trait", "true", "True", "try", "type", "typeof", "undefined", "unless",
    "unsafe", "use", "var", "virtual", "void", "volatile", "when",
    "where", "while", "with", "xor", "yield",
    NULL
  };
  for (int i = 0; kw[i]; i++)
    if (strcmp (w, kw[i]) == 0) return true;
  return false;
}

/* ── Context-aware identifier type detection ──────────────────────────────── */

enum IdRole { ROLE_UNKNOWN, ROLE_CLASS, ROLE_FUNCTION, ROLE_VARIABLE, ROLE_CONSTANT };

/* Detect what role an identifier plays based on surrounding context */
static enum IdRole
detect_role (const char *line, size_t id_pos, const char *ident, const char *lang)
{
  /* Look at what comes BEFORE this identifier */
  /* Build a prefix buffer (text before the identifier) */
  char prefix[512] = {0};
  size_t plen = id_pos < sizeof(prefix) - 1 ? id_pos : sizeof(prefix) - 1;
  memcpy(prefix, line, plen);
  prefix[plen] = '\0';

  /* Look at what comes AFTER this identifier (suffix) */
  size_t line_len = strlen(line);
  char suffix[256] = {0};
  size_t spos = id_pos + strlen(ident);
  size_t slen = (spos < line_len) ? line_len - spos : 0;
  if (slen >= sizeof(suffix)) slen = sizeof(suffix) - 1;
  memcpy(suffix, line + spos, slen);
  suffix[slen] = '\0';

  /* === Parameter detection (highest priority) === */
  /* If identifier is inside parentheses, it's likely a parameter */
  {
    bool in_parens = false;
    for (size_t p = 0; p < id_pos; p++)
      {
        if (line[p] == '(') in_parens = true;
        if (line[p] == ')') in_parens = false;
      }
    if (in_parens)
      return ROLE_VARIABLE;
  }

  /* === Class/Type detection === */
  /* Python/JS/PHP: class Foo */
  if (strstr(prefix, "class ") != NULL)
    return ROLE_CLASS;
  /* Go: type Foo struct — struct comes AFTER the name, so just check for type */
  if (lang && strcmp(lang, "go") == 0 && strstr(prefix, "type ") != NULL)
    return ROLE_CLASS;
  /* C: typedef struct Foo, struct Foo, or typedef name after } */
  if (strstr(prefix, "typedef struct ") != NULL || strstr(prefix, "struct ") != NULL)
    return ROLE_CLASS;
  if (lang && strcmp(lang, "c") == 0 && strchr(prefix, '}') != NULL)
    return ROLE_CLASS;

  /* === Function/Method detection === */
  /* Python: def foo */
  if (strstr(prefix, "def ") != NULL)
    return ROLE_FUNCTION;
  /* JS/PHP: function foo */
  if (strstr(prefix, "function ") != NULL)
    return ROLE_FUNCTION;
  /* Go: func foo */
  if (strstr(prefix, "func ") != NULL)
    return ROLE_FUNCTION;
  /* JS/PHP class methods: name( without 'function' keyword — check if indented and followed by ( */
  if (strchr(suffix, '(') != NULL && lang)
    {
      if (strcmp(lang, "javascript") == 0 || strcmp(lang, "php") == 0)
        {
          /* If prefix is only whitespace (indented method), it's a class method */
          bool only_spaces = true;
          for (size_t p = 0; prefix[p]; p++)
            if (prefix[p] != ' ' && prefix[p] != '\t')
              { only_spaces = false; break; }
          if (only_spaces && strlen(prefix) > 0)
            return ROLE_FUNCTION;
        }
    }
  /* C: return_type name( — detect '(' after identifier with a type-like prefix */
  if (strchr(suffix, '(') != NULL && lang && strcmp(lang, "c") == 0)
    {
      /* Trim trailing spaces from prefix for C type matching */
      size_t plen2 = strlen(prefix);
      while (plen2 > 0 && prefix[plen2 - 1] == ' ')
        prefix[--plen2] = '\0';

      /* Heuristic: prefix ends with a known C type or qualifier */
      const char *c_types[] = {
        "int", "void", "char", "float", "double", "long", "short",
        "unsigned", "signed", "size_t", "bool", "static", "extern",
        "inline", "const", "struct", "enum", "union",
        NULL
      };
      for (int t = 0; c_types[t]; t++)
        {
          size_t tlen = strlen(c_types[t]);
          if (plen2 >= tlen &&
              strncmp(prefix + plen2 - tlen, c_types[t], tlen) == 0)
            return ROLE_FUNCTION;
        }
    }

  /* === Constant detection === */
  /* All caps identifier: MAX_RETRIES, API_KEY, etc. */
  bool all_upper = true;
  for (size_t k = 0; ident[k]; k++)
    {
      if (islower((unsigned char)ident[k]) && ident[k] != '_')
        { all_upper = false; break; }
    }
  if (all_upper && strlen(ident) > 2)
    return ROLE_CONSTANT;

  /* Python: FOO = ... at module level (heuristic: no leading spaces) */
  if (lang && strcmp(lang, "python") == 0)
    {
      size_t sp = 0;
      while (sp < id_pos && line[sp] == ' ') sp++;
      if (sp == 0 && all_upper)
        return ROLE_CONSTANT;
    }

  /* Default: it's a variable */
  return ROLE_VARIABLE;
}

/* Get the expected style name for a role + language */
static const char *
role_expected_style (enum IdRole role, const char *lang)
{
  if (role == ROLE_CLASS) return "PascalCase";
  if (role == ROLE_CONSTANT) return "UPPER_SNAKE_CASE";

  if (lang)
    {
      if (strcmp(lang, "python") == 0) return "snake_case";
      if (strcmp(lang, "go") == 0) return "mixedCaps (camelCase, no underscores)";
      if (strcmp(lang, "javascript") == 0) return "camelCase";
      if (strcmp(lang, "php") == 0) return "camelCase or snake_case";
    }
  return "camelCase";
}

/* Check if an identifier matches the expected style for its role */
static bool
matches_role_style (const char *ident, enum IdRole role, const char *lang)
{
  if (!ident || !ident[0]) return true;

  /* Constants: must be UPPER_SNAKE_CASE */
  if (role == ROLE_CONSTANT)
    {
      for (int i = 0; ident[i]; i++)
        if (islower((unsigned char)ident[i]) && ident[i] != '_')
          return false;
      return true;
    }

  /* Classes: must be PascalCase */
  if (role == ROLE_CLASS)
    {
      if (!isupper((unsigned char)ident[0])) return false;
      if (strchr(ident, '_') != NULL) return false;
      return true;
    }

  /* Functions/Variables: language-dependent */
  if (role == ROLE_FUNCTION || role == ROLE_VARIABLE)
    {
      if (lang && strcmp(lang, "python") == 0)
        {
          /* Python: snake_case — no uppercase allowed */
          for (int i = 0; ident[i]; i++)
            if (isupper((unsigned char)ident[i]))
              return false;
          return true;
        }
      if (lang && strcmp(lang, "go") == 0)
        {
          /* Go: mixedCaps — no underscores allowed */
          if (strchr(ident, '_') != NULL) return false;
          return true;
        }
      if (lang && strcmp(lang, "php") == 0)
        {
          /* PHP: camelCase or snake_case — both are acceptable */
          return true;
        }
      /* JS/C: camelCase — no underscores, starts lowercase */
      if (strchr(ident, '_') != NULL) return false;
      if (!islower((unsigned char)ident[0])) return false;
      return true;
    }

  return true;
}

static void
show_identifier_violations (const char *path, const char *src, size_t len,
                            const char *lang, bool use_color)
{
  const char *cursor = src;
  const char *end = src + len;
  uint32_t line_no = 1;

  while (cursor < end)
    {
      const char *line_end = memchr (cursor, '\n', (size_t)(end - cursor));
      size_t line_len = line_end ? (size_t)(line_end - cursor) : (size_t)(end - cursor);
      char line_buf[4096];
      if (line_len >= sizeof (line_buf))
        line_len = sizeof (line_buf) - 1;
      memcpy (line_buf, cursor, line_len);
      line_buf[line_len] = '\0';

      /* Skip comment lines */
      size_t first = 0;
      while (first < line_len && line_buf[first] == ' ') first++;
      if (first < line_len && line_buf[first] == '#') goto next_line;
      if (first + 1 < line_len && line_buf[first] == '/' && line_buf[first + 1] == '/')
        goto next_line;

      /* Truncate line at inline comment (# or //) */
      for (size_t ci = 0; ci + 1 < line_len; ci++)
        {
          if (line_buf[ci] == '#') { line_len = ci; line_buf[ci] = '\0'; break; }
          if (line_buf[ci] == '/' && line_buf[ci + 1] == '/') { line_len = ci; line_buf[ci] = '\0'; break; }
        }

      for (size_t i = 0; i < line_len; )
        {
          /* Skip non-identifier chars and string literals */
          while (i < line_len && !isalpha ((unsigned char)line_buf[i]) && line_buf[i] != '_')
            {
              if (line_buf[i] == '\'' || line_buf[i] == '"' || line_buf[i] == '`')
                {
                  char q = line_buf[i]; i++;
                  while (i < line_len && line_buf[i] != q)
                    { if (line_buf[i] == '\\' && i + 1 < line_len) i++; i++; }
                  if (i < line_len) i++;
                }
              else if (i + 1 < line_len && line_buf[i] == '/' && line_buf[i + 1] == '*')
                { i += 2; while (i + 1 < line_len && !(line_buf[i] == '*' && line_buf[i+1] == '/')) i++; i += 2; }
              else
                i++;
            }
          if (i >= line_len) break;

          size_t id_start = i;
          while (i < line_len && (isalnum ((unsigned char)line_buf[i]) || line_buf[i] == '_'))
            i++;
          size_t id_len = i - id_start;
          if (id_len < 3) continue;

          char ident[256];
          if (id_len >= sizeof (ident)) id_len = sizeof (ident) - 1;
          memcpy (ident, line_buf + id_start, id_len);
          ident[id_len] = '\0';

          if (is_keyword (ident)) continue;

          /* Skip dunder methods (__init__, __construct, etc.) */
          if (ident[0] == '_' && ident[1] == '_') continue;

          /* Detect what role this identifier plays */
          enum IdRole role = detect_role (line_buf, id_start, ident, lang);

          /* Check if it matches the expected style for its role */
          if (!matches_role_style (ident, role, lang))
            {
              const char *expected = role_expected_style (role, lang);
              const char *role_str = (role == ROLE_CLASS) ? "class" :
                                     (role == ROLE_FUNCTION) ? "function" :
                                     (role == ROLE_CONSTANT) ? "constant" : "variable";
              if (use_color)
                printf (COL_WHITE "%s" COL_RESET ":" COL_BLUE "%u" COL_RESET ": "
                        COL_WHITE "%s" COL_RESET " ❯ " COL_ORANGE "%s is %s, use %s" COL_RESET "\n",
                        path, line_no, ident, role_str, ident, expected);
              else
                printf ("%s:%u: %s ❯ %s is %s, use %s\n",
                        path, line_no, ident, role_str, ident, expected);
            }
        }

next_line:
      line_no++;
      cursor = line_end ? line_end + 1 : end;
    }
}

/* ── Syntax check ─────────────────────────────────────────────────────────── */

static void
show_syntax_check (const char *lang, const char *path)
{
  if (!lang) return;
  SyntaxResult sr = check_syntax (lang, path);
  /* Extract just the filename from the path */
  const char *fname = strrchr (path, '/');
  fname = fname ? fname + 1 : path;
  if (g_color)
    {
      if (sr.passed)
        printf (COL_WHITE "Syntax check (%s) {" COL_CYAN "%s" COL_WHITE "}: " COL_GREEN "✓ PASS" COL_RESET "\n\n", lang, fname);
      else
        printf (COL_WHITE "Syntax check (%s) {" COL_CYAN "%s" COL_WHITE "}: " COL_RED "✗ FAIL" COL_RESET "\n%s\n\n", lang, fname, sr.message);
    }
  else
    {
      if (sr.passed)
        printf ("Syntax check (%s) {%s}: PASS\n\n", lang, fname);
      else
        printf ("Syntax check (%s) {%s}: FAIL\n%s\n\n", lang, fname, sr.message);
    }
}

/* ── Single file analysis ─────────────────────────────────────────────────── */

static int analyze_file (struct NomenConfig *cfg, const char *path);

static void
analyze_file_cb (struct NomenConfig *cfg, const char *filepath, void *userdata)
{
  (void)userdata;
  analyze_file (cfg, filepath);
}

static int
analyze_file (struct NomenConfig *cfg, const char *path)
{
  const char *lang = get_lang (cfg, path);

  /* ── Syntax check ──────────────────────────────────────────────────────── */
  if (!cfg->no_syntax && !cfg->json)
    show_syntax_check (lang, path);

  /* ── Identifier mode ───────────────────────────────────────────────────── */
  if (cfg->identifier_mode)
    {
      size_t len = 0;
      char *src = read_entire_file (path, &len);
      if (src)
        {
          if (g_color)
            printf (COL_BOLD "Identifier results:" COL_RESET "\n");
          else
            printf ("Identifier results:\n");

          show_identifier_violations (path, src, len, lang, g_color);
          free (src);
        }
      printf ("\n");
      return 0;
    }

  /* ── Search mode ───────────────────────────────────────────────────────── */
  if (cfg->n_search_terms > 0)
    {
      size_t len = 0;
      char *src = read_entire_file (path, &len);
      if (src)
        {
          if (g_color)
            printf (COL_BOLD "Search results:" COL_RESET "\n");
          else
            printf ("Search results:\n");
          search_in_file (path, src, len, (const char **)cfg->search_terms, cfg->n_search_terms);
          free (src);
        }
      printf ("\n");
      return 0;
    }

  /* ── Dictionary mode ───────────────────────────────────────────────────── */
  if (cfg->dict_mode)
    {
      size_t len = 0;
      char *src = read_entire_file (path, &len);
      if (src)
        {
          if (g_color)
            printf (COL_BOLD "Dictionary classification:" COL_RESET "\n");
          else
            printf ("Dictionary classification:\n");
          show_dict_info (path, src, len);
          free (src);
        }
      printf ("\n");
      return 0;
    }

  /* ── Standard semantic analysis ────────────────────────────────────────── */
  reporter_init (cfg->json, false);
  int rc = run_nomen_parser (cfg, path);
  reporter_finish ();
  return rc;
}

/* ── Main ─────────────────────────────────────────────────────────────────── */

int
main (int argc, char **argv)
{
  struct NomenConfig cfg = {
    .language    = NULL,
    .n_paths     = 0,
    .n_search_terms = 0,
    .dict_mode   = false,
    .identifier_mode = false,
    .json        = false,
    .strict      = false,
    .no_context  = false,
    .no_syntax   = false,
    .verbose     = false
  };

  load_config_file (&cfg, ".");

  int rc = parse_arguments (&cfg, argc, argv);
  if (rc == -2)
    { nomen_config_cleanup (&cfg); return 0; }
  if (rc < 0)
    { nomen_config_cleanup (&cfg); return 1; }
  if (cfg.n_paths == 0)
    {
      fprintf (stderr, "Error: No input files or directories specified.\n");
      fprintf (stderr, "Usage: nomenclature [OPTIONS] FILE|DIR...\n");
      fprintf (stderr, "       nomenclature -l LANG -d PATH [-i|-s TERM...]\n");
      nomen_config_cleanup (&cfg);
      return 1;
    }

  g_color = !cfg.json && isatty (STDOUT_FILENO);

  /* ── Banner ────────────────────────────────────────────────────────────── */
  if (!cfg.json)
    {
      printf ("\n");
      if (g_color)
        printf (COL_GREEN COL_BOLD "You are using nomenclature v0.4.1" COL_RESET "\n");
      else
        printf ("You are using nomenclature v0.4.1\n");
      if (cfg.language)
        {
          if (g_color)
            printf (COL_WHITE "(Language: %s)" COL_RESET "\n\n", cfg.language);
          else
            printf ("(Language: %s)\n\n", cfg.language);
        }
      else
        printf ("\n");
    }

  /* ── Analyze each path ─────────────────────────────────────────────────── */
  int exit_code = 0;
  for (int i = 0; i < cfg.n_paths; i++)
    {
      int pt = path_type (cfg.paths[i]);
      if (pt == 1)
        {
          if (analyze_file (&cfg, cfg.paths[i]) != 0)
            exit_code = 1;
        }
      else if (pt == 0)
        {
          if (cfg.identifier_mode || cfg.n_search_terms > 0 || cfg.dict_mode)
            {
              int n = scan_directory_cb (&cfg, cfg.paths[i], analyze_file_cb, NULL);
              if (n < 0)
                { fprintf (stderr, "Error: Failed to scan directory %s\n", cfg.paths[i]); exit_code = 1; }
              else if (cfg.verbose)
                printf ("Scanned %d file(s) in %s\n", n, cfg.paths[i]);
            }
          else
            {
              reporter_init (cfg.json, false);
              int n = scan_directory (&cfg, cfg.paths[i]);
              reporter_finish ();
              if (n < 0)
                { fprintf (stderr, "Error: Failed to scan directory %s\n", cfg.paths[i]); exit_code = 1; }
              else if (cfg.verbose)
                printf ("Scanned %d file(s) in %s\n", n, cfg.paths[i]);
            }
        }
      else
        {
          fprintf (stderr, "Error: %s is not a file or directory\n", cfg.paths[i]);
          exit_code = 1;
        }
    }

  if (cfg.strict && reporter_warning_count () > 0)
    exit_code = 1;

  nomen_config_cleanup (&cfg);
  return exit_code;
}
