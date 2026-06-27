CC = gcc
CFLAGS = -Wall -Wextra -O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 -fPIE -Isrc -Ilib/tree-sitter/lib/include
LDFLAGS = -pie -ldl

SRCS = src/main.c src/utils/safe_string.c src/utils/cli.c \
       src/utils/file_reader.c src/utils/dir_scanner.c \
       src/utils/config_file.c src/parser/parser_dispatcher.c \
       src/parser/parser_python.c src/parser/ast_walker.c \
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

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

test: $(TARGET)
	./tests/run_tests.sh

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean test
