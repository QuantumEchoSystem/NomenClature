#include "context_check.h"
#include "../dictionary/dictionary.h"
#include <string.h>
#include <ctype.h>

static bool is_bill (const char *w) {
  static const char *const b[] = { "amount", "billing", "calculate", "calculator", "invoice", "limit", "payment", "price", "qty", "tax", "total" };
  for (size_t i = 0; i < sizeof(b) / sizeof(b[0]); i++) if (strcmp (b[i], w) == 0) return true;
  return false;
}

static bool
scan_words (const char *name, bool check_billing)
{
  int len = strlen (name), start = 0;
  for (int i = 0; i <= len; i++)
    {
      bool trans = (i > 0 && islower (name[i - 1]) && isupper (name[i]));
      if (name[i] == '_' || isdigit (name[i]) || name[i] == '\0' || trans)
        {
          if (i > start)
            {
              char buf[64] = {0};
              int w_len = (i - start < 63) ? (i - start) : 63;
              for (int k = 0; k < w_len; k++) buf[k] = tolower (name[start + k]);
              bool ok = check_billing ? (is_bill (buf) || in_tech_dict (buf)) : is_bill (buf);
              if (check_billing && !ok) return false;
              if (!check_billing && ok) return true;
            }
          start = trans ? i : (i + 1);
        }
    }
  return check_billing;
}

bool
check_context_appropriateness (const char *name, const char *ctx)
{
  if (!ctx || !scan_words (ctx, false)) return true;
  return scan_words (name, true);
}
