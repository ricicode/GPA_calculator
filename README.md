# GPA Calculator

A lightweight, interactive terminal-based GPA calculator written in modern **C++23**. Manage your courses, grades, and credit weights in a clean, Vim-style TUI with real-time weighted GPA calculation.

## Preview

```text
 COURSE |  VALUE | WEIGHT
--------+--------+--------
 ZAL    |    1.5 |      6
 ZDM    |    2.5 |      5
 ZSO    |    1.5 |      5


GPA: 1.81


[J] Down    [K] Up    [A] Add New Grade    [E] Edit Selected Grade    [D] Delete Selected Grade    [Q] Quit
```

## Features

- **Real-time weighted GPA calculation** — optionally combine new semester grades with your existing GPA entered at startup.
- **Interactive TUI** — clean, aligned table with row highlighting and no external dependencies.
- **Quick editing** — press `Enter` during editing to keep existing values unchanged.
- **Vim-like navigation** — fast keyboard-only workflow.

## Requirements

- **OS:** macOS or Linux (uses `stty` for raw terminal mode and ANSI escape codes)
- **Compiler:** C++23-compatible compiler with `<print>` support (e.g., Clang 18+ or GCC 14+)
- **Build System:** CMake 3.20+

## Build & Run

```bash
# Clone the repository
git clone <https://github.com/ricicode/GPA_calculator>
cd gpa_calculator

# Configure and build
cmake -B build
cmake --build build

# Run
./build/gpa_calculator
```

## Controls

| Key | Action                                                          |
| :-: | :-------------------------------------------------------------- |
| `j` | Move selection down                                             |
| `k` | Move selection up                                               |
| `a` | Add a new grade                                                 |
| `e` | Edit the selected grade _(press `Enter` to keep current value)_ |
| `d` | Delete the selected grade                                       |
| `q` | Quit                                                            |

## Project Structure

```text
.
├── CMakeLists.txt       # CMake build configuration (C++23)
├── main.cpp             # Entry point
├── app.h / app.cpp      # Main loop, input handling, and raw terminal mode
├── table.h / table.cpp  # Table state, rendering, and GPA calculation
├── grade.h              # Grade data structure
└── terminal.h           # ANSI color and cursor escape sequences
```
