# NomenClature

[![License: AGPL-3.0](https://img.shields.io/badge/License-AGPL--3.0-blue.svg)](COPYING)
[![Version](https://img.shields.io/badge/version-0.4.1-green.svg)](https://github.com/QuantumEchoSystem/NomenClature/releases)
[![CI](https://github.com/QuantumEchoSystem/NomenClature/actions/workflows/ci.yml/badge.svg)](https://github.com/QuantumEchoSystem/NomenClature/actions)

**The Art and Science of Naming Things Right.**

> *Your code works. But does it speak?*

---

## What's in a Name?

**Nomen** — from Latin: *name*.  
**Clature** — from *Nomenclature*: *a system of naming*.  
**NomenClature**: the art and science of naming things correctly.

Pronunciation: **no-men-klay-cher**  
Alias: **Nomen**

NomenClature is a semantic linter that reads your source code and tells you
whether your identifiers are *meaningful* — or just noise. It runs the
language's own interpreter first to catch syntax errors, then analyzes
every variable, function, and class name against English dictionaries,
technical jargon, and anti-pattern lists.

---

## Quick Start

```bash
# Build
make

# Analyze a PHP file (syntax + semantics)
./build/bin/nomenclature -l php -d src/payment.php

# Check naming conventions
./build/bin/nomenclature -l php -d src/ -i

# Search for an identifier
./build/bin/nomenclature -l php -d src/ -s sendToApi

# Show dictionary classification
./build/bin/nomenclature -l python -d main.py --dict

# JSON output for CI
./build/bin/nomenclature --json -l php -d src/
```

---

## How It Works

NomenClature runs in **three phases**:

```
┌─────────────────────────────────────────────────────────────┐
│  Phase 1: Syntax Check                                      │
│  Runs the language's own interpreter:                       │
│    php -l / python3 -m py_compile / node --check / gcc ...  │
├─────────────────────────────────────────────────────────────┤
│  Phase 2: Semantic Analysis                                 │
│  Parses the AST or scans patterns, then:                    │
│    • Checks naming style (camelCase, snake_case, PascalCase)│
│    • Validates identifier meaning against dictionaries      │
│    • Detects context mismatches (e.g. "widget" in billing)  │
├─────────────────────────────────────────────────────────────┤
│  Phase 3: Report                                            │
│  Colored terminal output, JSON, or structured diagnostics   │
│  with suggestions for better names                          │
└─────────────────────────────────────────────────────────────┘
```

---

## Supported Languages

| Language    | Syntax Check              | Analysis          |
|------------|---------------------------|-------------------|
| Python     | `python3 -m py_compile`   | Tree-sitter AST   |
| PHP        | `php -l`                  | Pattern fallback  |
| JavaScript | `node --check`            | Pattern fallback  |
| C          | `gcc -fsyntax-only`       | Pattern fallback  |
| Go         | `go vet`                  | Pattern fallback  |

All languages work **without** tree-sitter parser libraries — pattern-based
fallback analysis is always available.

---

## Dictionary System

Every identifier is split into words (`calculateTotalPrice` → `calculate`,
`total`, `price`) and checked against three dictionaries:

| Dictionary     | Purpose                          | Example Words                    |
|---------------|----------------------------------|----------------------------------|
| **Core**      | Common English words (~900)      | `calculate`, `total`, `user`     |
| **Tech**      | Programming abbreviations (~40)  | `api`, `cfg`, `err`, `obj`       |
| **Anti**      | Meaningless placeholders (~10)   | `foo`, `bar`, `tmp`, `baz`       |

Use `--dict` to see how your code's identifiers map to these dictionaries.

---

## Usage

```
nomenclature [OPTIONS] FILE|DIR...
nomenclature -l LANG -d PATH [-s TERM...] [--dict]
```

### Core Options

| Flag                    | Description                                      |
|------------------------|--------------------------------------------------|
| `-l, --language LANG`  | Force language (python, c, javascript, php, go)  |
| `-d, --dir PATH`       | Input file or directory (repeatable)             |
| `-s, --search TERM`    | Search for specific identifier(s) (repeatable)   |
| `-i, --identifier`     | Show identifier naming convention violations     |
| `--dict`               | Show dictionary classification for identifiers   |

### Output Options

| Flag              | Description                                   |
|------------------|-----------------------------------------------|
| `-j, --json`     | Machine-readable JSON output                   |
| `--no-syntax`    | Skip interpreter syntax check                  |
| `--no-context`   | Suppress context-appropriateness warnings      |
| `--strict`       | Exit with code 1 if any warnings found         |
| `-v, --verbose`  | Print extra information during analysis        |
| `-V, --version`  | Show version and exit                          |
| `-h, --help`     | Show help and exit                             |

### Examples

```bash
# Scan a PHP directory
nomenclature -l php -d src/

# Check naming conventions
nomenclature -l php -d src/ -i

# Search for a specific identifier
nomenclature -l php -d src/ -s sendToApi -s processPayment

# Show dictionary info
nomenclature -l python -d main.py --dict

# JSON output for CI pipelines
nomenclature --json --strict -l python -d src/

# Backward compatible (positional args, auto-detect language)
nomenclature src/main.py
```

---

## Configuration

Create a `.nomenclature.toml` in your project root:

```toml
[nomenclature]
language = "php"
strict = true
no-context = false
```

NomenClature searches upward from the current directory to find this file.

---

## Output Formats

### Terminal (default)

```
You are using nomenclature v0.4.1
(Language: php)

Syntax check (php): PASS

payment.php:15: [style] Style violation in 'processTx'
payment.php:15: [semantic] Meaningless identifier 'processTx'
    → processTransaction
```

### JSON (`--json`)

```json
[
  {
    "file": "payment.php",
    "line": 15,
    "kind": "style",
    "message": "Style violation in 'processTx'"
  },
  {
    "file": "payment.php",
    "line": 15,
    "kind": "semantic",
    "message": "Meaningless identifier 'processTx'",
    "suggestion": "processTransaction"
  }
]
```

### Dictionary (`--dict`)

```
Dictionary classification:
payment.php:3  calculate          → [core]
payment.php:3  total              → [core]
payment.php:3  price              → [core]
payment.php:5  api                → [tech]
payment.php:5  cfg                → [tech]
```

### Search (`-s`)

```
Search results:
src/payment.php:13:         $res = $this->sendToApi($tx);
src/payment.php:26:     private function sendToApi($payload) {
```

### Identifier Mode (`-i`)

```
Identifier results:
src/payment.php:4: user_management ❯ class is user_management, use PascalCase
src/payment.php:8: user_name ❯ variable is user_name, use camelCase
src/payment.php:12: get_user_by_id ❯ function is get_user_by_id, use camelCase
```

---

## Exit Codes

| Code | Meaning                                          |
|------|--------------------------------------------------|
| `0`  | No issues found (or warnings without `--strict`) |
| `1`  | Issues found with `--strict`, or runtime error   |

---

## Building from Source

### Requirements

- GCC or Clang (C99)
- GNU Make
- libdl (standard on Linux/macOS)

### Build

```bash
make                # Build binary and shared library
make test           # Run test suite (20 unit + 14 integration)
make clean          # Remove all build artifacts
```

Build output lives in `build/`:

```
build/bin/nomenclature          Binary
build/lib/libtree-sitter-*.so   Shared libraries
build/obj/...                   Object files
build/tests/test_unit           Test binary
```

### Install

```bash
sudo ./install.sh               # Install to /usr/local
PREFIX=$HOME/.local ./install.sh # Custom prefix
```

---

## Project Structure

```
nomenclature/
├── AUTHORS              Contributors
├── COPYING              AGPL-3.0 license
├── ChangeLog            Developer changes
├── INSTALL              Build instructions
├── Makefile             GNU-style build system
├── NEWS                 User-visible changes
├── README.md            This file
├── build/               All build output (gitignored)
├── docs/                Documentation
│   ├── API.md           Library API reference
│   ├── ARCHITECTURE.md  Internal architecture
│   └── EXTENDING.md     Adding new languages
├── lib/                 Vendored dependencies (tree-sitter)
├── src/                 Source code
│   ├── analyzer/        Style, semantic, context, syntax checkers
│   ├── dictionary/      Core, tech, and anti-pattern dictionaries
│   ├── parser/          AST walker, language profiles, fallback
│   ├── suggester/       Name suggestion engine
│   └── utils/           CLI, config, reporter, file I/O
└── tests/               Test suite and fixtures
```

---

## For Agents

**Stop reading files to find naming issues.** One command does it all.

### Token Savings

| Method | Tokens (100 files) |
|--------|-------------------|
| Read files manually | ~50,000 |
| `nomenclature --json -l python -d src/` | ~2,000 |

### Why Use It?

If NomenClature is installed, an AI agent should run it **first** before
exploring code manually. Instead of reading 10+ files to understand naming
patterns, one command provides:
- All identifier roles (class, function, variable, constant)
- Naming violations across the entire codebase
- Specific locations for refactoring

This saves tokens and gives a complete picture in seconds.

### Use Cases

- **Code review**: Find all naming violations in one pass
- **Refactoring**: Locate specific identifiers with `-s`
- **Quality gate**: Run before commit with `--strict`

### Quick Start

```bash
# Get full analysis (JSON for parsing)
nomenclature --json -l python -d src/

# Find a specific identifier
nomenclature -l php -d src/ -s processPayment

# Check naming conventions
nomenclature -l python -d src/ -i
```

---

## License

Copyright (C) 2026 Quantum EchoSystem <mohsensamadinejad@proton.me>

NomenClature is free software: you can redistribute it and/or modify
it under the terms of the [GNU Affero General Public License v3](COPYING)
as published by the Free Software Foundation.

This program is distributed in the hope that it will be useful,
but **without any warranty**; without even the implied warranty of
merchantability or fitness for a particular purpose. See the
[GNU Affero General Public License](COPYING) for more details.

---

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

Bug reports: https://github.com/QuantumEchoSystem/NomenClature/issues
