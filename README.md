# Tree

A lightweight C implementation of the Unix `tree` command that recursively lists directories and files in a visual tree structure.

## What It Does

Given a target directory (or the current working directory `.` by default), the program traverses the filesystem and prints a hierarchical view of all entries:

```text
├── .vscode
│   ├── c_pp_properties.json
│   └── settings.json
├── main.c
└── README.md
```

- **Directories** are highlighted in bold blue using ANSI escape codes (`\e[1;34m`).
- **Branch connectors** (`├──`, `└──`, `|   `) are drawn based on whether each entry is the last item in its directory and whether its ancestor directories have remaining siblings.
- **Hidden/special entries** `.` and `..` are skipped to prevent infinite recursion.

## How It Works

1. **`main()`** — Parses an optional directory path from `argv[1]` (defaults to `.`) and initializes an `ancestors` array (up to depth 1024) to track tree-line indentation.
2. **`read_entries()`** — Opens a directory with `opendir()`, reads entries via `readdir()`, skips `.` and `..`, checks `DT_DIR` to identify directories, and stores them in a dynamically allocated `Entry` array.
3. **`walk()`** — Iterates over the entries at the current depth, prints the appropriate indentation and branch connector, records whether the current entry is the last sibling in `ancestors[depth]`, and recursively walks into subdirectories.
4. **`print_prefix()` & `print_file()`** — Format the vertical tree lines and colorize directory names.

## Build & Run

Compile with `gcc`:

```bash
gcc main.c -o tree
```

Run on the current directory:

```bash
./tree
```

Run on a specific directory:

```bash
./tree /path/to/directory
```
