#!/usr/bin/env bash
# NomenClature test runner
# Run from: nomenclature/tests/   OR   nomenclature/ (auto-detects)

# -- Locate the nomenclature root (parent of tests/) --------------------------
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$SCRIPT_DIR/.."          # always points to nomenclature/
BIN="$ROOT/nomenclature"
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
make -C "$ROOT" -j"$(nproc)" 2>&1 | tail -3
echo

if [ ! -x "$BIN" ]; then
  echo -e "${RED}ERROR: Binary not found at $BIN — aborting.${RESET}"
  exit 1
fi

# -- Test 1: good file — should not crash (exit 0 or 1 both ok) ---------------
section "Test 1: good_python.py (no crash)"
if "$BIN" "$FIX/good_python.py" >/dev/null 2>&1; then
  pass "good_python.py: ran cleanly (exit 0)"
else
  # Exit 1 is acceptable (warnings), as long as it didn't segfault etc.
  CODE=$?
  if [ $CODE -le 1 ]; then
    pass "good_python.py: ran without crash (exit $CODE)"
  else
    fail "good_python.py: unexpected exit code $CODE"
  fi
fi

# -- Test 2: bad file — must produce warnings (exit 1) ------------------------
section "Test 2: bad_python.py (should have warnings → exit 1)"
"$BIN" "$FIX/bad_python.py" >/dev/null 2>&1 && \
  fail "bad_python.py: expected warnings but got exit 0" || \
  pass "bad_python.py: exit 1 as expected (warnings found)"

# -- Test 3: directory scanning -----------------------------------------------
section "Test 3: directory scanning"
"$BIN" "$FIX" >/dev/null 2>&1 && DSCAN_CODE=0 || DSCAN_CODE=$?
if [ "$DSCAN_CODE" -le 1 ]; then
  pass "directory scan completes (exit $DSCAN_CODE)"
else
  fail "directory scan crashed (exit $DSCAN_CODE)"
fi

# -- Test 4: JSON output -------------------------------------------------------
section "Test 4: --json output format"
JSON_OUT=$("$BIN" --json "$FIX/bad_python.py" 2>/dev/null || true)
if echo "$JSON_OUT" | grep -q '^\['; then
  pass "JSON output starts with '['"
else
  fail "JSON output malformed — got: $(echo "$JSON_OUT" | head -1)"
fi

# -- Test 5: --version flag ---------------------------------------------------
section "Test 5: --version flag"
VER=$("$BIN" --version 2>&1 || true)
if echo "$VER" | grep -q '0\.3\.0'; then
  pass "--version reports 0.3.0 (got: $VER)"
else
  fail "--version unexpected output: $VER"
fi

# -- Test 6: config file support ----------------------------------------------
section "Test 6: .nomenclature.toml config file"
CFG_TMP="$(mktemp -d)"
# Write a config that enables verbose
cat > "$CFG_TMP/.nomenclature.toml" <<'EOF'
[nomenclature]
verbose = true
EOF
# Run from that directory so load_config_file finds it
VERBOSE_OUT=$(cd "$CFG_TMP" && "$BIN" "$FIX/good_python.py" 2>&1 || true)
if echo "$VERBOSE_OUT" | grep -qi 'NomenClature'; then
  pass ".nomenclature.toml read: verbose flag activated"
else
  fail ".nomenclature.toml not picked up (got: $(echo "$VERBOSE_OUT" | head -2))"
fi
rm -rf "$CFG_TMP"

# -- Test 7: JavaScript fallback analysis ---------------------------------
section "Test 7: JavaScript fallback analysis"
JS_OUT=$("$BIN" "$FIX/bad_js.js" 2>&1 || true)
if echo "$JS_OUT" | grep -qi 'Parser library\|Failed to parse'; then
  fail "bad_js.js: parser fallback failed"
elif echo "$JS_OUT" | grep -qi '\[style\]\|\[semantic\]'; then
  pass "bad_js.js: analyzed with warnings"
else
  fail "bad_js.js: no warnings produced"
fi

# -- Test 8: PHP fallback analysis ----------------------------------------
section "Test 8: PHP fallback analysis"
PHP_OUT=$("$BIN" "$FIX/bad_php.php" 2>&1 || true)
if echo "$PHP_OUT" | grep -qi 'Parser library\|Failed to parse'; then
  fail "bad_php.php: parser fallback failed"
elif echo "$PHP_OUT" | grep -qi '\[style\]\|\[semantic\]'; then
  pass "bad_php.php: analyzed with warnings"
else
  fail "bad_php.php: no warnings produced"
fi

# -- Summary ------------------------------------------------------------------
echo
echo -e "${BOLD}Results: ${GREEN}$PASS passed${RESET}${BOLD}, ${RED}$FAIL failed${RESET}"
[ "$FAIL" -eq 0 ]
