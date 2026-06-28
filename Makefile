# ──────────────────────────────────────────────────────────────────────────────
# NomenClature — GNU-style Makefile
# All build output is placed under build/ to keep the source tree pristine.
# ──────────────────────────────────────────────────────────────────────────────

CC       = gcc
CFLAGS   = -Wall -Wextra -O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 \
           -fPIE -Isrc -Ilib/tree-sitter/lib/include
LDFLAGS  = -pie -ldl

# ── Build directories ─────────────────────────────────────────────────────────
BUILD      = build
BIN_DIR    = $(BUILD)/bin
LIB_DIR    = $(BUILD)/lib
OBJ_DIR    = $(BUILD)/obj
TEST_DIR   = $(BUILD)/tests

# ── Source files ──────────────────────────────────────────────────────────────
SRCS = src/main.c \
       src/utils/safe_string.c src/utils/cli.c src/utils/file_reader.c \
       src/utils/dir_scanner.c src/utils/config_file.c \
       src/utils/config_cleanup.c src/utils/reporter.c \
       src/parser/parser_dispatcher.c src/parser/ast_walker.c \
       src/parser/lang_profile.c src/parser/parse_runner.c \
       src/analyzer/style_check.c src/analyzer/semantic_check.c \
       src/analyzer/analyzer.c src/analyzer/context_check.c \
       src/analyzer/soundex.c src/analyzer/phonetic_check.c \
       src/analyzer/syntax_check.c \
       src/suggester/name_generator.c \
       src/dictionary/dict_anti.c src/dictionary/dict_tech.c \
       src/dictionary/dict_core.c

TREE_SITTER_SRC = lib/tree-sitter/lib/src/lib.c

# ── Object files (mirror src/ layout under build/obj/) ────────────────────────
OBJS       = $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(SRCS))
TS_OBJ     = $(OBJ_DIR)/lib/tree-sitter-lib.o

# ── Targets ───────────────────────────────────────────────────────────────────
TARGET     = $(BIN_DIR)/nomenclature
SHARED_LIB = $(LIB_DIR)/libtree-sitter-python.so
TEST_BIN   = $(TEST_DIR)/test_unit

# ── Shared library sources ────────────────────────────────────────────────────
PYTHON_PARSER_SRCS = lib/tree-sitter-python/src/parser.c \
                     lib/tree-sitter-python/src/scanner.c

# ══════════════════════════════════════════════════════════════════════════════
#  Default target
# ══════════════════════════════════════════════════════════════════════════════

all: $(SHARED_LIB) $(TARGET)
	@echo ""
	@echo "  Build complete."
	@echo "    Binary  : $(TARGET)"
	@echo "    Library : $(SHARED_LIB)"
	@echo ""

# ══════════════════════════════════════════════════════════════════════════════
#  Shared library
# ══════════════════════════════════════════════════════════════════════════════

$(SHARED_LIB): $(PYTHON_PARSER_SRCS) | $(LIB_DIR)
	$(CC) -shared -fPIC -Wall -Wextra -O2 -o $@ $^ \
		-Ilib/tree-sitter-python/src

# ══════════════════════════════════════════════════════════════════════════════
#  Main binary
# ══════════════════════════════════════════════════════════════════════════════

$(TARGET): $(OBJS) $(TS_OBJ) | $(BIN_DIR)
	$(CC) $(OBJS) $(TS_OBJ) -o $@ $(LDFLAGS)

# ── Compile .c → .o (preserve directory structure) ────────────────────────────

$(OBJ_DIR)/%.o: src/%.c | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TS_OBJ): $(TREE_SITTER_SRC) | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# ── Ensure build directories exist ────────────────────────────────────────────

$(BIN_DIR) $(LIB_DIR) $(OBJ_DIR) $(TEST_DIR):
	mkdir -p $@

# ══════════════════════════════════════════════════════════════════════════════
#  Tests
# ══════════════════════════════════════════════════════════════════════════════

$(TEST_BIN): tests/test_unit.c src/analyzer/soundex.c src/utils/safe_string.c \
             src/analyzer/style_check.c src/analyzer/semantic_check.c \
             src/analyzer/context_check.c \
             src/dictionary/dict_core.c src/dictionary/dict_tech.c \
             src/dictionary/dict_anti.c src/analyzer/phonetic_check.c \
             | $(TEST_DIR)
	$(CC) $(CFLAGS) -o $@ tests/test_unit.c src/analyzer/soundex.c \
		src/utils/safe_string.c src/analyzer/style_check.c \
		src/analyzer/semantic_check.c src/analyzer/context_check.c \
		src/dictionary/dict_core.c src/dictionary/dict_tech.c \
		src/dictionary/dict_anti.c src/analyzer/phonetic_check.c \
		lib/tree-sitter/lib/src/lib.c

test-unit: $(TEST_BIN)
	@$(TEST_BIN)

test: $(TARGET) test-unit
	@./tests/run_tests.sh

# ══════════════════════════════════════════════════════════════════════════════
#  Clean
# ══════════════════════════════════════════════════════════════════════════════

clean:
	rm -rf $(BUILD)

# ══════════════════════════════════════════════════════════════════════════════

.PHONY: all clean test test-unit
