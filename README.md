# ScriptShell 🐚

<div align="center">

[![C](https://img.shields.io/badge/C-11-A8B9CC?style=flat&logo=c)](https://isocpp.org)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

**Interactive shell with smart completion and macros**

</div>

## Overview

ScriptShell is a modern interactive shell written in C with smart completion, macro recording, and built-in commands.

## Features

| Feature | Description |
|---------|-------------|
| 🔄 **Macros** | Save and run command sequences |
| 📜 **History** | Full command history with search |
| ⌨️ **Completion** | Tab completion for commands |
| 🎨 **Colors** | Syntax highlighting |
| ⚡ **Fast** | Pure C, minimal dependencies |

## Quick Start

### Build

```bash
make
```

### Run

```bash
./scriptshell
```

## Commands

### Built-in Commands

| Command | Description |
|---------|-------------|
| `cd <dir>` | Change directory |
| `pwd` | Print working directory |
| `ls [opts]` | List directory |
| `help` | Show help |
| `clear` | Clear screen |
| `history` | Show command history |

### Macro Commands

| Command | Description |
|---------|-------------|
| `macro list` | List all macros |
| `macro save <name>` | Save last command as macro |
| `macro run <name>` | Run a macro |
| `macro del <name>` | Delete a macro |

## Usage

```bash
# Basic usage
$ ls -la
$ cd /tmp
$ pwd

# Macros
$ ls -la
$ macro save mylist    # Save 'ls -la' as 'mylist'
$ macro run mylist     # Run the macro
$ macro del mylist     # Delete it
```

## Shortcuts

| Shortcut | Action |
|----------|--------|
| Tab | Auto-complete |
| Ctrl+C | Cancel input |
| Ctrl+D | Exit shell |
| Up/Down | History navigation |

## Architecture

```
scriptshell/
├── src/
│   └── main.c       # Shell implementation
├── Makefile
└── README.md
```

## License

MIT License - see [LICENSE](LICENSE)

---

<div align="center">

Built with 🔥 by [Anvil](https://github.com/buildermaleon)

</div>
