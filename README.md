# Directory Tree

A simple command-line directory tree visualizer written in C. Recursively displays files and directories in a hierarchical structure, with colored directory names and tree-style connectors.

## Preview

```text
├── Documents
│   ├── Projects
│   │   ├── main.c
│   │   └── README.md
│   └── notes.txt
├── Downloads
│   └── image.png
└── main.c
```

## Requirements

- GCC or Clang
- Linux / macOS / WSL

## Build

```bash
gcc main.c -o dirtree
```

## Usage

Display the current directory:

```bash
./dirtree
```

Display a specific directory:

```bash
./dirtree /path/to/directory
```

