# Contributing to NomenClature

Thank you for your interest in contributing to NomenClature!

## Development Setup

1. Clone the repository:
```bash
git clone https://github.com/QuantumEchoSystem/NomenClature.git
cd nomenclature
```

2. Build the project:
```bash
make
```

3. Run tests:
```bash
make test
```

**Note:** `make test` builds and runs both unit tests (20) and integration tests (14).

## Project Structure

```
src/
├── main.c              # Entry point
├── nomen_core.h        # Core data structures
├── analyzer/           # Analysis engines
├── parser/             # Language parsers
├── dictionary/         # Word lists
├── suggester/          # Name suggestions
└── utils/              # Utilities
```

## Adding a New Language Parser

1. Create parser file: `src/parser/parser_LANGUAGE.c`
2. Implement node classification function
3. Add language profile to `src/parser/lang_profile.c`
4. Update `src/parser/parser_dispatcher.c` to load the parser
5. Add test fixtures in `tests/fixtures/`

## Code Style

- Follow GNU coding standards
- Use 2-space indentation
- Maximum line length: 80 characters
- Add comments for complex logic
- Run `make test` before submitting

## Submitting Changes

1. Fork the repository
2. Create a feature branch: `git checkout -b feature-name`
3. Make your changes and add tests
4. Ensure all tests pass: `make test`
5. Commit with clear messages
6. Push to your fork
7. Open a Pull Request

## Reporting Issues

Please include:
- Operating system and version
- NomenClature version (`./nomenclature --version`)
- Steps to reproduce
- Expected vs actual behavior
- Sample code that triggers the issue

## Questions?

Open an issue or join our discussions!
