bin_PROGRAMS = nomenclature

nomenclature_SOURCES = \
	main.c \
	utils/safe_string.c \
	utils/cli.c \
	utils/file_reader.c \
	utils/dir_scanner.c \
	utils/config_file.c \
	utils/config_cleanup.c \
	utils/reporter.c \
	parser/parser_dispatcher.c \
	parser/ast_walker.c \
	parser/lang_profile.c \
	parser/parse_runner.c \
	analyzer/style_check.c \
	analyzer/semantic_check.c \
	analyzer/analyzer.c \
	analyzer/context_check.c \
	analyzer/soundex.c \
	analyzer/phonetic_check.c \
	analyzer/syntax_check.c \
	suggester/name_generator.c \
	dictionary/dict_anti.c \
	dictionary/dict_tech.c \
	dictionary/dict_core.c \
	../lib/tree-sitter/lib/src/lib.c

nomenclature_CFLAGS = \
	-Wall -Wextra -Werror \
	-O2 \
	-fstack-protector-strong \
	-D_FORTIFY_SOURCE=2 \
	-fPIE \
	-I$(top_srcdir)/src \
	-I$(top_srcdir)/lib/tree-sitter/lib/include

nomenclature_LDFLAGS = -pie
nomenclature_LDADD = -ldl -lm
