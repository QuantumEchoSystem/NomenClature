CC = gcc
CFLAGS = -Wall -Wextra -O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 -fPIE -Isrc -Ilib/tree-sitter/lib/include
LDFLAGS = -pie -ldl
PYTHON_PARSER_SRCS = lib/tree-sitter-python/src/parser.c lib/tree-sitter-python/src/scanner.c
PYTHON_PARSER = libtree-sitter-python.so

SRCS = src/main.c src/utils/safe_string.c src/utils/cli.c \
       src/utils/file_reader.c src/utils/dir_scanner.c \
       src/utils/config_file.c src/utils/config_cleanup.c \
       src/parser/parser_dispatcher.c \
       src/parser/ast_walker.c \
       src/parser/lang_profile.c \
       src/parser/parse_runner.c src/analyzer/style_check.c \
       src/utils/reporter.c src/dictionary/dict_anti.c \
       src/dictionary/dict_tech.c src/dictionary/dict_core.c \
       src/analyzer/semantic_check.c src/analyzer/analyzer.c \
       src/analyzer/context_check.c src/analyzer/soundex.c \
       src/analyzer/phonetic_check.c \
       src/suggester/name_generator.c lib/tree-sitter/lib/src/lib.c
OBJS = $(SRCS:.c=.o)
TARGET = nomenclature

all: $(PYTHON_PARSER) $(TARGET)

$(PYTHON_PARSER): $(PYTHON_PARSER_SRCS)
	$(CC) -shared -fPIC -Wall -Wextra -O2 -o $@ $(PYTHON_PARSER_SRCS) \
		-Ilib/tree-sitter-python/src

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

test-unit: tests/test_unit
	./tests/test_unit

tests/test_unit: tests/test_unit.c src/analyzer/soundex.c src/utils/safe_string.c
	$(CC) $(CFLAGS) -o $@ tests/test_unit.c src/analyzer/soundex.c \
		src/utils/safe_string.c

test: $(TARGET) test-unit
	./tests/run_tests.sh

clean:
	rm -f $(OBJS) $(TARGET) $(PYTHON_PARSER) tests/test_unit

.PHONY: all clean test test-unit
