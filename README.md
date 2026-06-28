# NomenClature

[![CI](https://github.com/nomenclature/nomenclature/workflows/CI/badge.svg)](https://github.com/nomenclature/nomenclature/actions)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

> Your code works. But does it speak?

NomenClature is a lightweight semantic linter for source code that checks whether identifiers are meaningful and follow naming conventions.

## Features

- 🔍 **Semantic Analysis**: Validates identifier meaningfulness using English + technical dictionaries
- 🎨 **Style Checking**: Enforces camelCase, snake_case, PascalCase conventions
- 🌍 **Multi-Language**: Python (full), JavaScript/PHP (pattern-based)
- ⚡ **Fast**: Built in C with Tree-sitter parsing
- 🔧 **Configurable**: `.nomenclature.toml` configuration support
- 🤖 **CI-Ready**: JSON output for automation
- 🔊 **Phonetic Matching**: Detects typos with Soundex

## Quick Start

### Build

```bash
make
```

### Usage

Analyze a file:
```bash
./nomenclature path/to/file.py
```

Analyze a directory:
```bash
./nomenclature src/
```

JSON output for CI:
```bash
./nomenclature --json src/ > report.json
```

### Installation

```bash
sudo ./install.sh
```

Or specify custom prefix:
```bash
PREFIX=$HOME/.local ./install.sh
```

## Configuration

Create `.nomenclature.toml` in your project root:

```toml
[nomenclature]
verbose = true
language = "python"  # or "javascript", "php"
strict = false
json = false
no-context = false
```

## Examples

### Good Code ✓
```python
class UserAccount:
    def calculate_monthly_fee(self, subscription_type):
        base_price = 10.0
        return base_price * subscription_type.multiplier
```

### Bad Code ✗
```python
class xProc:                    # ✗ cryptic class name
    def DoThing(self, x, y):    # ✗ mixed case, meaningless names
        tmp = x + y             # ✗ anti-pattern "tmp"
        RESULT = tmp            # ✗ style violation
        return RESULT
```

## Command-Line Options

- `--version` - Show version
- `--json` - JSON output format
- `--verbose` - Detailed output
- `--strict` - Treat warnings as errors
- `--language=LANG` - Force language (python, javascript, php)
- `--no-context` - Disable context checking

## Development

### Requirements
- GCC or Clang
- Make
- Tree-sitter library (included)

### Build from Source
```bash
git clone https://github.com/nomenclature/nomenclature.git
cd nomenclature
make
make test
```

### Run Tests
```bash
make test
```

### Project Structure
```
src/
├── analyzer/     # Analysis engines
├── parser/       # Language parsers
├── dictionary/   # Word lists
├── suggester/    # Name suggestions
└── utils/        # Utilities

tests/
├── fixtures/     # Test files
└── run_tests.sh  # Test runner

docs/
├── API.md        # API documentation
├── ARCHITECTURE.md
└── EXTENDING.md  # Adding languages
```

## Documentation

- [API Reference](docs/API.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Extension Guide](docs/EXTENDING.md)
- [Contributing](CONTRIBUTING.md)

## Supported Checks

### Style Issues
- Inconsistent casing (camelCase vs snake_case)
- Single-letter variable names
- Consecutive underscores
- All-caps non-constants

### Semantic Issues
- Meaningless names (x, tmp, data, obj)
- Non-dictionary words
- Anti-patterns (foo, bar, blah)
- Cryptic abbreviations

### Context Issues
- Variable shadowing
- Redundant naming in context
- Type-inconsistent names

## Roadmap

- [ ] Auto-fix suggestions
- [ ] More language support (Java, Go, Rust)
- [ ] IDE plugins (VSCode, Vim)
- [ ] Custom dictionary support
- [ ] Machine learning-based suggestions
- [ ] Comment quality checking

## Contributing

We welcome contributions! See [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

## License

MIT License - see [LICENSE](LICENSE) file.

## Credits

- Built with [Tree-sitter](https://tree-sitter.github.io/)
- Inspired by naming best practices from Clean Code and SOLID principles

## Support

- [Report Issues](https://github.com/nomenclature/nomenclature/issues)
- [Discussions](https://github.com/nomenclature/nomenclature/discussions)

---

**Make your code speak clearly.** 🗣️
