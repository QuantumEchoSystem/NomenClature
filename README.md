# NomenClature

Your code works. But does it speak?

NomenClature is a lightweight semantic linter for source code that checks
whether identifiers are meaningful and follow naming conventions.

## Features

- Analyze Python source files and directories
- Report naming and semantic issues
- Support JSON output for automation
- Read configuration from .nomenclature.toml
- Work as a command-line tool for local development and CI

## Build

Build the binary with:

```bash
make
```

## Usage

Analyze a single file:

```bash
./nomenclature path/to/file.py
```

Analyze a directory:

```bash
./nomenclature path/to/project/
```

The tool also supports JavaScript and PHP fallback analysis for common identifier patterns when a Tree-sitter parser library is not available.

Emit machine-readable JSON:

```bash
./nomenclature --json path/to/file.py
```

Show version:

```bash
./nomenclature --version
```

## Configuration

Create a .nomenclature.toml file in the project root or working directory:

```toml
[nomenclature]
verbose = true
```

## Testing

Run the bundled regression tests with:

```bash
make test
```

The test script builds the project and verifies common success and failure cases.
