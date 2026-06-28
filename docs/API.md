# NomenClature API Documentation

## Core Data Structures

### `struct NomenConfig`
Global configuration structure for NomenClature.

**Fields:**
- `const char *language` - Target language (e.g., "python", "javascript")
- `bool fix` - Auto-fix mode (not yet implemented)
- `bool json` - Output in JSON format
- `bool strict` - Treat warnings as errors
- `bool no_context` - Disable context-aware analysis
- `bool verbose` - Enable verbose output

**Functions:**
- `void nomen_config_cleanup(struct NomenConfig *cfg)` - Free allocated resources

---

## Parser Module

### `enum IdentifierType`
Classification of identifiers.

**Values:**
- `ID_VARIABLE` - Variable identifier
- `ID_FUNCTION` - Function/method identifier
- `ID_CLASS` - Class/type identifier
- `ID_CONSTANT` - Constant identifier

### Functions

**`const TSLanguage *nomen_load_parser(const char *lang_name)`**
- Dynamically loads a Tree-sitter parser library
- Returns: Parser language object or NULL on failure

**`enum IdentifierType nomen_python_id_type(TSNode node, const char *src)`**
- Determines the type of a Python identifier from AST node
- Returns: Identifier type classification

---

## Analyzer Module

### `void nomen_analyze_identifier(...)`
High-level analysis dispatcher for identifiers.

**Parameters:**
- `const char *name` - Identifier name
- `enum IdentifierType type` - Type classification
- `uint32_t line` - Line number in source
- `const char *path` - File path
- `const char *ctx` - Context (enclosing function/class)
- `const char *lang` - Language name

**Behavior:**
Runs style checks, semantic validation, and phonetic analysis.

---

## Style Checker

### `void check_identifier_style(...)`
Validates naming conventions.

**Checks:**
- camelCase for variables and functions
- PascalCase for classes
- UPPER_SNAKE_CASE for constants
- snake_case (Python-specific)
- Single-letter names
- Consecutive underscores

---

## Dictionary Module

### `bool dict_core_lookup(const char *word)`
Checks if word exists in core English dictionary.

### `bool dict_tech_lookup(const char *word)`
Checks if word is a recognized technical term.

### `bool dict_anti_lookup(const char *word)`
Checks if word is an anti-pattern (tmp, data, obj, etc.).

---

## Phonetic Module

### `void soundex(const char *name, char *code)`
Generates Soundex phonetic code for similarity matching.

**Parameters:**
- `name` - Input word
- `code` - Output buffer (must be 5 bytes)

**Example:**
```c
char code[5];
soundex("Smith", code);
// code = "S530"
```

---

## Utility Functions

### Safe String Operations
- `void safe_strcpy(char *dest, const char *src, size_t size)`
- `void safe_strcat(char *dest, const char *src, size_t size)`

### Configuration
- `int load_config_file(struct NomenConfig *cfg, const char *start_dir)`
  - Searches for `.nomenclature.toml` up the directory tree
  - Returns: 1 if found, 0 otherwise

### Reporter
- `void reporter_init(bool json_mode, bool force_color)`
- `void report_warning(const char *type, const char *path, uint32_t line, const char *msg)`
- `int reporter_warning_count(void)`
- `void reporter_finish(void)`

---

## Extending NomenClature

### Adding a New Language

1. **Create parser file**: `src/parser/parser_LANGUAGE.c`

```c
enum IdentifierType
nomen_LANGUAGE_id_type(TSNode node, const char *src)
{
  const char *type = ts_node_type(node);
  
  if (strcmp(type, "function_definition") == 0)
    return ID_FUNCTION;
  // ... more classifications
  
  return ID_VARIABLE;
}
```

2. **Update dispatcher**: Add to `parser_dispatcher.c`

3. **Add language profile**: Update `lang_profile.c`

4. **Add tests**: Create fixtures in `tests/fixtures/`
