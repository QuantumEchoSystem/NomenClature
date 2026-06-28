#include "nomen_core.h"
#include "utils/cli.h"
#include "utils/reporter.h"
#include "utils/dir_scanner.h"
#include "utils/config_file.h"
#include "utils/file_reader.h"
#include "parser/parse_runner.h"
#include "analyzer/syntax_check.h"
#include "analyzer/semantic_check.h"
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

#define C(c, s) (g_color ? c s COL_RESET : s)

/* ── Dictionary lookup helper ─────────────────────────────────────────────── */

static const char *
word_origin (const char *word)
{
  if (in_core_dict (word)) return "core";
  if (in_tech_dict (word)) return "tech";
  if (in_anti_dict (word)) return "anti-pattern";
  return "unknown";
}

/* ── Identifier splitter (reuse same logic as semantic_check) ─────────────── */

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
          /* Case-insensitive search */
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
                  /* Print: path:line: matched content */
                  if (g_color)
                    printf (COL_WHITE "%s" COL_RESET ":" COL_BLUE "%u" COL_RESET ": ", path, line_no);
                  else
                    printf ("%s:%u: ", path, line_no);

                  /* Highlight the match in the line */
                  if (g_color)
                    {
                      printf ("%.*s" COL_ORANGE COL_BOLD "%.*s" COL_RESET "%s\n",
                              (int)i, line_buf,
                              (int)tlen, line_buf + i,
                              line_buf + i + tlen);
                    }
                  else
                    printf ("%s\n", line_buf);
                  break;  /* one match per line per term is enough */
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

      /* Extract identifiers from the line (simple heuristic) */
      for (size_t i = 0; i < line_len; )
        {
          /* Skip to next identifier start */
          while (i < line_len && !isalpha ((unsigned char)line_buf[i]) && line_buf[i] != '_')
            i++;
          if (i >= line_len) break;

          /* Read identifier */
          size_t id_start = i;
          while (i < line_len && (isalnum ((unsigned char)line_buf[i]) || line_buf[i] == '_'))
            i++;
          size_t id_len = i - id_start;
          if (id_len < 2) continue;

          char ident[256];
          if (id_len >= sizeof (ident)) id_len = sizeof (ident) - 1;
          memcpy (ident, line_buf + id_start, id_len);
          ident[id_len] = '\0';

          /* Split into words and check each */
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
  /* Resolve language */
  const char *lang = cfg->language;
  if (!lang)
    {
      /* Auto-detect from extension */
      const char *dot = strrchr (path, '.');
      if (dot)
        {
          if (strcasecmp (dot, ".py") == 0) lang = "python";
          else if (strcasecmp (dot, ".js") == 0 || strcasecmp (dot, ".ts") == 0) lang = "javascript";
          else if (strcasecmp (dot, ".php") == 0) lang = "php";
          else if (strcasecmp (dot, ".c") == 0 || strcasecmp (dot, ".h") == 0) lang = "c";
          else if (strcasecmp (dot, ".go") == 0) lang = "go";
        }
    }

  /* ── Step 1: Syntax check via interpreter ─────────────────────────────── */
  if (!cfg->no_syntax && !cfg->json && lang)
    {
      SyntaxResult sr = check_syntax (lang, path);
      if (g_color)
        {
          if (sr.passed)
            printf (COL_WHITE "Syntax check (%s): " COL_GREEN "✓ PASS" COL_RESET "\n\n", lang);
          else
            printf (COL_WHITE "Syntax check (%s): " COL_RED "✗ FAIL" COL_RESET "\n" COL_RED "%s" COL_RESET "\n\n", lang, sr.message);
        }
      else
        {
          if (sr.passed)
            printf ("Syntax check (%s): PASS\n\n", lang);
          else
            printf ("Syntax check (%s): FAIL\n%s\n\n", lang, sr.message);
        }
    }

  /* ── Step 2: Search mode ──────────────────────────────────────────────── */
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
    }

  /* ── Step 3: Dictionary mode ──────────────────────────────────────────── */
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
    }

  /* ── Step 4: Semantic analysis ────────────────────────────────────────── */
  if (!cfg->search_terms || cfg->n_search_terms == 0)
    {
      reporter_init (cfg->json, false);
      int rc = run_nomen_parser (cfg, path);
      reporter_finish ();
      return rc;
    }

  return 0;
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
    .json        = false,
    .strict      = false,
    .no_context  = false,
    .no_syntax   = false,
    .verbose     = false
  };

  /* Load config file first so CLI flags can override it */
  load_config_file (&cfg, ".");

  int rc = parse_arguments (&cfg, argc, argv);
  if (rc == -2)
    {
      nomen_config_cleanup (&cfg);
      return 0;
    }
  if (rc < 0)
    {
      nomen_config_cleanup (&cfg);
      return 1;
    }
  if (cfg.n_paths == 0)
    {
      fprintf (stderr, "Error: No input files or directories specified.\n");
      fprintf (stderr, "Usage: nomenclature [OPTIONS] FILE|DIR...\n");
      fprintf (stderr, "       nomenclature -l LANG -d PATH [-s TERM...]\n");
      nomen_config_cleanup (&cfg);
      return 1;
    }

  /* Detect TTY for color */
  g_color = !cfg.json && isatty (STDOUT_FILENO);

  /* ── Banner (suppress in JSON mode) ─────────────────────────────────── */
  if (!cfg.json)
    {
      printf ("\n");
      if (g_color)
        printf (COL_GREEN COL_BOLD "You are using nomenclature v0.4.0" COL_RESET "\n");
      else
        printf ("You are using nomenclature v0.4.0\n");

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

  /* ── Analyze each path ──────────────────────────────────────────────── */
  int exit_code = 0;
  for (int i = 0; i < cfg.n_paths; i++)
    {
      int pt = path_type (cfg.paths[i]);
      if (pt == 1)
        {
          /* Single file */
          if (analyze_file (&cfg, cfg.paths[i]) != 0)
            exit_code = 1;
        }
      else if (pt == 0)
        {
          /* Directory — use scan_directory_cb to handle search/dict/analysis */
          if (cfg.n_search_terms > 0 || cfg.dict_mode)
            {
              /* Custom callback for search/dict modes on directories */
              int n = scan_directory_cb (&cfg, cfg.paths[i],
                                         analyze_file_cb, &cfg);
              if (n < 0)
                {
                  fprintf (stderr, "Error: Failed to scan directory %s\n", cfg.paths[i]);
                  exit_code = 1;
                }
              else if (cfg.verbose)
                printf ("Scanned %d file(s) in %s\n", n, cfg.paths[i]);
            }
          else
            {
              /* Standard analysis mode */
              reporter_init (cfg.json, false);
              int n = scan_directory (&cfg, cfg.paths[i]);
              reporter_finish ();
              if (n < 0)
                {
                  fprintf (stderr, "Error: Failed to scan directory %s\n", cfg.paths[i]);
                  exit_code = 1;
                }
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
