#!/usr/bin/env bash
# NomenClature test runner
# Run from: nomenclature/tests/   OR   nomenclature/ (auto-detects)

# -- Locate the nomenclature root (parent of tests/) --------------------------
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$SCRIPT_DIR/.."          # always points to nomenclature/
BIN="$ROOT/build/bin/nomenclature"
FIX="$SCRIPT_DIR/fixtures"

PASS=0
FAIL=0

# ANSI colors (only when running on a tty)
if [ -t 1 ]; then
  GREEN="\033[32m"; RED="\033[31m"; CYAN="\033[36m"; RESET="\033[0m"; BOLD="\033[1m"
else
  GREEN=""; RED=""; CYAN=""; RESET=""; BOLD=""
fi

pass() { echo -e "${GREEN}[PASS]${RESET} $1"; ((PASS++)); }
fail() { echo -e "${RED}[FAIL]${RESET} $1"; ((FAIL++)); }
section() { echo -e "\n${BOLD}${CYAN}==> $1${RESET}"; }

# -- Build --------------------------------------------------------------------
section "Building nomenclature..."
make -C "$ROOT" -j"$(nproc 2>/dev/null || echo 2)" 2>&1 | tail -5
echo

if [ ! -x "$BIN" ]; then
  echo -e "${RED}ERROR: Binary not found at $BIN — aborting.${RESET}"
  exit 1
fi

if [ ! -f "$ROOT/build/lib/libtree-sitter-python.so" ]; then
  fail "libtree-sitter-python.so not built"
else
  pass "libtree-sitter-python.so present"
fi

# -- Test 1: good file — should exit 0 without --strict ----------------------
section "Test 1: good_python.py (clean exit without --strict)"
if "$BIN" "$FIX/good_python.py" --no-syntax >/dev/null 2>&1; then
  pass "good_python.py: exit 0 as expected"
else
  fail "good_python.py: unexpected exit code $?"
fi

# -- Test 2: bad file — warnings printed, exit 1 only with --strict -----------
section "Test 2: bad_python.py (warnings + --strict exit 1)"
BAD_OUT=$("$BIN" "$FIX/bad_python.py" --no-syntax 2>&1 || true)
if echo "$BAD_OUT" | grep -qi '\[style\]\|\[semantic\]'; then
  pass "bad_python.py: style/semantic warnings produced"
else
  fail "bad_python.py: no warnings in output"
fi
"$BIN" --strict "$FIX/bad_python.py" --no-syntax >/dev/null 2>&1 && \
  fail "bad_python.py --strict: expected exit 1" || \
  pass "bad_python.py --strict: exit 1 as expected"

# -- Test 3: directory scanning (includes .php) ------------------------------
section "Test 3: directory scanning"
DSCAN_OUT=$("$BIN" "$FIX" --no-syntax 2>&1 || true)
if echo "$DSCAN_OUT" | grep -qi 'bad_php\.php'; then
  pass "directory scan includes bad_php.php"
else
  fail "directory scan did not analyze bad_php.php"
fi

# -- Test 4: JSON output -------------------------------------------------------
section "Test 4: --json output format"
JSON_OUT=$("$BIN" --json "$FIX/bad_python.py" --no-syntax 2>/dev/null || true)
if echo "$JSON_OUT" | grep -q '^\[' && echo "$JSON_OUT" | grep -q '"kind"'; then
  pass "JSON output is a well-formed array with diagnostics"
else
  fail "JSON output malformed — got: $(echo "$JSON_OUT" | head -1)"
fi

# -- Test 5: --version flag ---------------------------------------------------
section "Test 5: --version flag"
VER=$("$BIN" --version 2>&1 || true)
if echo "$VER" | grep -q '0\.4\.1'; then
  pass "--version reports 0.4.1 (got: $VER)"
else
  fail "--version unexpected output: $VER"
fi

# -- Test 6: config file support ----------------------------------------------
section "Test 6: .nomenclature.toml config file"
CFG_TMP="$(mktemp -d)"
cat > "$CFG_TMP/.nomenclature.toml" <<'EOF'
[nomenclature]
verbose = true
EOF
VERBOSE_OUT=$(cd "$CFG_TMP" && "$BIN" "$FIX/good_python.py" --no-syntax 2>&1 || true)
if echo "$VERBOSE_OUT" | grep -qi 'nomenclature'; then
  pass ".nomenclature.toml read: verbose flag activated"
else
  fail ".nomenclature.toml not picked up (got: $(echo "$VERBOSE_OUT" | head -2))"
fi
rm -rf "$CFG_TMP"

# -- Test 7: --no-context disables context warnings ---------------------------
section "Test 7: --no-context flag"
CTX_OUT=$("$BIN" "$FIX/billing_context.py" --no-syntax 2>&1 || true)
NOCTX_OUT=$("$BIN" --no-context "$FIX/billing_context.py" --no-syntax 2>&1 || true)
CTX_COUNT=$(echo "$CTX_OUT" | grep -ci '\[context\]' || true)
NOCTX_COUNT=$(echo "$NOCTX_OUT" | grep -ci '\[context\]' || true)
if [ "$CTX_COUNT" -gt 0 ] && [ "$NOCTX_COUNT" -eq 0 ]; then
  pass "--no-context suppresses context warnings ($CTX_COUNT -> $NOCTX_COUNT)"
else
  fail "--no-context: expected context warnings without flag (got $CTX_COUNT), none with (got $NOCTX_COUNT)"
fi

# -- Test 8: JavaScript fallback analysis ---------------------------------
section "Test 8: JavaScript fallback analysis"
JS_OUT=$("$BIN" "$FIX/bad_js.js" --no-syntax 2>&1 || true)
if echo "$JS_OUT" | grep -qi 'Parser library\|Failed to parse'; then
  fail "bad_js.js: parser fallback failed"
elif echo "$JS_OUT" | grep -qi '\[style\]\|\[semantic\]'; then
  pass "bad_js.js: analyzed with warnings"
else
  fail "bad_js.js: no warnings produced"
fi

# -- Test 9: PHP fallback analysis ----------------------------------------
section "Test 9: PHP fallback analysis"
PHP_OUT=$("$BIN" "$FIX/bad_php.php" --no-syntax 2>&1 || true)
if echo "$PHP_OUT" | grep -qi 'Parser library\|Failed to parse'; then
  fail "bad_php.php: parser fallback failed"
elif echo "$PHP_OUT" | grep -qi '\[style\]\|\[semantic\]'; then
  pass "bad_php.php: analyzed with warnings"
else
  fail "bad_php.php: no warnings produced"
fi

# -- Test 10: unit tests -------------------------------------------------------
section "Test 10: unit tests"
if make -C "$ROOT" test-unit 2>&1 | grep -q 'tests passed'; then
  pass "test_unit: all unit tests passed"
else
  fail "test_unit: unit tests failed"
fi

# -- Test 11: search mode ------------------------------------------------------
section "Test 11: search mode (-s flag)"
SEARCH_OUT=$("$BIN" -l php -d "$FIX/bad_php.php" -s BadName --no-syntax 2>&1 || true)
if echo "$SEARCH_OUT" | grep -qi 'BadName'; then
  pass "search mode: found 'BadName' in bad_php.php"
else
  fail "search mode: did not find 'BadName'"
fi

# -- Test 12: dictionary mode --------------------------------------------------
section "Test 12: dictionary mode (--dict flag)"
DICT_OUT=$("$BIN" -l php -d "$FIX/bad_php.php" --dict --no-syntax 2>&1 || true)
if echo "$DICT_OUT" | grep -qi '\[core\]\|\[tech\]\|\[anti'; then
  pass "dict mode: showed dictionary classification"
else
  fail "dict mode: no classification shown"
fi

# -- Summary ------------------------------------------------------------------
echo
echo -e "${BOLD}Results: ${GREEN}$PASS passed${RESET}${BOLD}, ${RED}$FAIL failed${RESET}"
[ "$FAIL" -eq 0 ]
