# NomenClature Architecture

## Overview

NomenClature is a semantic linter that analyzes source code identifiers for meaningfulness and style compliance. Built in C for performance and portability.

## High-Level Architecture

```
┌─────────────┐
│   CLI       │ parse arguments, load config
└──────┬──────┘
       │
       ▼
┌─────────────────┐
│ File Scanner    │ traverse directories
└──────┬──────────┘
       │
       ▼
┌─────────────────┐
│ Parser Loader   │ dlopen tree-sitter parsers
└──────┬──────────┘
       │
       ▼
┌─────────────────┐
│  AST Walker     │ traverse syntax tree
└──────┬──────────┘
       │
       ▼
┌─────────────────────────────────┐
│         Analyzer                │
│  ┌──────────┬──────────────┐    │
│  │ Style    │ Semantic     │    │
│  │ Checker  │ Checker      │    │
│  └──────────┴──────────────┘    │
└──────┬──────────────────────────┘
       │
       ▼
┌─────────────────┐
│   Reporter      │ output warnings (text/JSON)
└─────────────────┘
```

## Module Breakdown

### 1. **CLI & Configuration** (`src/utils/`)
- `cli.c`: Command-line argument parsing
- `config_file.c`: TOML configuration loader
- Walks up directory tree to find `.nomenclature.toml`

### 2. **File Management** (`src/utils/`)
- `dir_scanner.c`: Recursive directory traversal
- `file_reader.c`: Safe file reading
- Filters by extension (.py, .js, .php)

### 3. **Parser System** (`src/parser/`)
- `parser_dispatcher.c`: Dynamic library loader (dlopen)
- `parser_python.c`: Python AST node classifier
- `ast_walker.c`: Generic tree traversal
- `lang_profile.c`: Language-specific rules
- `parse_runner.c`: Orchestrates parsing pipeline

**Design:** Uses Tree-sitter for robust parsing. Falls back to regex for unsupported languages.

### 4. **Analysis Engine** (`src/analyzer/`)

#### Style Checker (`style_check.c`)
Validates naming conventions:
- **camelCase**: JavaScript/PHP variables, methods
- **PascalCase**: classes (all languages)
- **snake_case**: Python variables, functions
- **UPPER_SNAKE_CASE**: constants (all languages)
- **mixedCaps**: Go variables, functions (no underscores)
- PHP accepts both camelCase and snake_case for functions/variables

#### Semantic Checker (`semantic_check.c`)
Validates word meaningfulness:
1. Split identifiers (camelCase → ["camel", "case"])
2. Check each word against dictionaries:
   - Core English words (5000+ common words)
   - Technical terms (API, HTTP, JSON, etc.)
   - Anti-patterns (tmp, data, obj, etc.)
3. Flag cryptic or meaningless identifiers

#### Context-Aware Identifier Detection (in `-i` mode)
When using `-i` flag, identifier roles are detected from surrounding context:
- **Class/Type detection**: `class`, `typedef struct`, `type ... struct`
- **Function detection**: `def`, `function`, `func`, return type before `(`
- **Constant detection**: UPPER_SNAKE_CASE, module-level constants
- **Parameter detection**: identifiers inside parentheses are variables
- **Magic methods skipped**: `__init__`, `__construct`, `toString`, etc.

#### Context Checker (`context_check.c`)
Analyzes identifier in scope:
- Checks for shadowing
- Validates parameter names against function context
- Detects redundant prefixes (e.g., `user_name` in `User` class)

#### Phonetic Checker (`phonetic_check.c`)
Detects typos using Soundex:
- Compares similar-sounding identifiers
- Suggests corrections for near-misses

### 5. **Dictionary System** (`src/dictionary/`)
Fast binary search on sorted const arrays:
- `dict_core.c`: 5000 common English words
- `dict_tech.c`: 500+ technical terms
- `dict_anti.c`: Known anti-patterns

**Performance:** O(log n) lookups, no heap allocation.

### 6. **Reporter** (`src/utils/reporter.c`)
Outputs warnings in human or JSON format:
- Color-coded output (auto-detects TTY)
- Grouped by file and line
- JSON schema for CI integration

### 7. **Suggester** (`src/suggester/name_generator.c`)
Generates alternative names (future feature):
- Based on context and type
- Uses synonym dictionary
- Applies language conventions

## Data Flow

1. **Input**: File path or directory
2. **Load**: Read source code into memory
3. **Parse**: Generate AST with Tree-sitter
4. **Walk**: Visit each identifier node
5. **Classify**: Determine type (variable, function, class)
6. **Analyze**: Run style + semantic checks
7. **Report**: Emit warnings
8. **Exit**: Return code (0 = clean, 1 = warnings)

## Error Handling

- Parser errors: Fall back to pattern matching
- Missing libraries: Graceful degradation
- File I/O errors: Skip file, continue processing
- Memory limits: Validate buffer sizes with safe_string

## Extension Points

### Adding a Language
1. Build tree-sitter parser library
2. Implement `nomen_LANG_id_type()` in `parser/parser_LANG.c`
3. Add language profile with style rules
4. Update dispatcher to load new parser

### Adding a Check
1. Create new checker in `analyzer/`
2. Call from `analyzer.c` dispatch function
3. Use `report_warning()` to emit results
4. Add test fixture

## Performance Characteristics

- **Startup**: ~5ms (parser loading)
- **Parse**: ~10ms per 1000 LOC
- **Analysis**: ~1ms per identifier
- **Memory**: ~2MB baseline + AST overhead
- **Scalability**: Linear with codebase size

## Security

- **No code execution**: Static analysis only
- **Buffer safety**: All string ops use bounds checking
- **Stack protection**: Compiled with `-fstack-protector-strong`
- **Position-independent**: PIE enabled
- **Fortify**: `_FORTIFY_SOURCE=2`
