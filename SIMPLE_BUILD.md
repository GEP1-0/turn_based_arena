# Sambubu Arena · current build guide

Use this guide while developing the arena. `BUILDING.md` describes the advanced configuration saved in `backups/advanced-config.tar.gz`.

## Start here

Open the folder containing `Makefile` in VS Code. Run commands from that folder. Each build sends all seven current source files to G++ in one command. G++ compiles each separately, then links them into one executable if compilation succeeds.

| Goal | Terminal | VS Code |
| --- | --- | --- |
| Build Debug | `make` or `make debug` | **Ctrl+Shift+B** |
| Debug with GDB | `make debug && gdb ./build/debug/turn_based_arena` | Set a breakpoint with **F9** and press **F5** |
| Build Release | `make release` | **Ctrl+Shift+P**, **Tasks: Run Task**, **Build Release** |
| Delete both builds | `make clean` | **Tasks: Run Task**, **Clean Project** |

**Use `make release` for Release.** The previous `make MODE=release` sets a variable that the simple Makefile ignores, so it would run the default Debug build.

To run the game directly after a successful build, choose one of these commands.

```bash
make debug && ./build/debug/turn_based_arena
make release && ./build/release/turn_based_arena
```

Bash runs the right side of `&&` only if the left side succeeds. This prevents accidentally starting yesterday's executable after a failed build. The leading `./` means the path starts in the current directory. If you start GDB from the terminal, enter `break main`, then `run` to stop at the game's entry point.

## Makefile, line by line

Try `make -n debug` and `make -n release`. The `-n` option prints the commands these recipes would run. Comparing the two outputs is a quick way to see what the variables below expand to.

| Line | Meaning |
| --- | --- |
| 1 | `CXX := /usr/bin/g++` gives the C++ compiler driver a short name. Make evaluates the right side of `:=` immediately. Later, `$(CXX)` inserts that path. |
| 2 | `CXXFLAGS` starts the list of options shared by Debug and Release. The final backslash continues the assignment onto the next line. |
| 3 | The rest of the strict warnings belong to that same variable. The table below explains each option. |
| 4 | `$(wildcard ...)` finds matching files when Make reads the file. `*.cpp` covers the root. The other three patterns cover `combat_system`, `states` and `input_validation`. Make stores the resulting list in `SOURCES`. |
| 5, 7, 11, 15 | Blank lines separate the sections for readability. |
| 6 | `.PHONY` declares three action names. Make runs the requested action even if a file with that name exists. This also makes every build a full rebuild. |
| 8 | `debug:` begins the first ordinary target. That makes Debug the default when you type `make`. |
| 9 | `mkdir -p build/debug` creates the directory and its parents as needed. The command also succeeds if the directory exists. |
| 10 | Insert the compiler and shared options, add Debug options, insert the source list and write the executable to `build/debug/turn_based_arena`. |
| 12 | `release:` starts the action selected by `make release`. |
| 13 | Create the separate Release output directory. Both executables can exist at the same time. |
| 14 | Compile and link the same sources with Release options. Write the executable to `build/release/turn_based_arena`. |
| 16 | `clean:` starts the cleanup action. |
| 17 | `rm -rf build` deletes the whole build directory. `-r` includes subdirectories and `-f` skips prompts and tolerates missing files. Keep source files, notes and backups outside this directory. |

Lines 9, 10, 13, 14 and 17 begin with a **tab**. In this Makefile, a tab tells Make that the line is a command belonging to the target above it. Replacing tabs with spaces can cause a “missing separator” error.

### The flags on lines 2 and 3

| Option | What it does |
| --- | --- |
| `-std=c++26` | Select GCC's C++26 language mode. The installed GCC 15.2 implements a draft of this standard. |
| `-I.` | Add the project root to the header search path. This lets a source in a subdirectory include `"constexpr_values/action_states.h"`. |
| `-Iinput_validation` | Add a second search directory so `combat_system/confirm_action.cpp` can include `"input_functions.h"` by its short name. |
| `-pedantic-errors` | Treat required standard diagnostics and certain other conformance problems as errors. |
| `-Wall` | Enable a broad group of warnings, including unused local variables. |
| `-Wextra` | Enable additional checks, including the ignored type qualifier in the current aura cast. |
| `-Weffc++` | Check selected C++ design practices. Many of these concern classes and constructors, which you will encounter as you continue LearnCpp. |
| `-Wconversion` | Warn about implicit conversions that might change a value, such as storing a floating-point result in an integer. |
| `-Wsign-conversion` | Warn about implicit changes between signed and unsigned types. Think about a negative adjustment applied to unsigned health. |
| `-Werror` | Turn enabled warnings into errors. A warning can therefore stop the build. |
| `-Wshadow` | Warn when a declaration hides another name, such as a second local `roundCounter` inside the loop. |

### The flags on lines 10 and 14

| Option | Meaning |
| --- | --- |
| `-ggdb` | Include information GDB uses to relate machine instructions to your source lines and variables. |
| `-O0` | Use optimization level zero. This usually makes stepping through code easier. The first character after the dash is the letter O. |
| `-D_GLIBCXX_ASSERTIONS` | Define the macro `_GLIBCXX_ASSERTIONS` to enable extra checks in selected GNU C++ standard library operations. |
| `-O2` | Optimize the Release executable. An optimized function may have fewer visible local variables when debugging. |
| `-DNDEBUG` | Define `NDEBUG`, disabling ordinary `assert` checks from `<cassert>`. Keep required calculations outside assertions. `static_assert` still works. |
| `-o path` | Name the output executable. Lowercase `o` means output. |

**Adding a file.** A new `states/inventory.cpp` is discovered automatically. For a new directory such as `physics/`, add `physics/*.cpp` inside the parentheses on line 4. The wildcard only covers the listed directories. Headers enter through `#include`. Since each build recompiles every source, every saved header edit is picked up without dependency records. G++ still creates temporary objects internally. The project keeps only the final executables.

## Reading the three JSON files

Braces `{}` group named settings. Brackets `[]` hold a list. A comma separates neighboring entries. Lines that only open or close these groups are included below. The `version` field identifies each configuration's file format. Your C++ standard is set separately.

### .vscode/tasks.json

This file connects VS Code's build commands to the Makefile. VS Code starts these tasks in the workspace folder by default.

| Lines | Meaning |
| --- | --- |
| 1–3 | Open the file, select task format `2.0.0` and begin the list of tasks. |
| 4, 12, 20 | Begin the settings for Debug, Release and Clean respectively. |
| 5, 13, 21 | `label` names each task in VS Code. The debugger also looks up `Build Debug` by this exact name. |
| 6, 14, 22 | `type: process` starts the program directly with the supplied arguments. |
| 7, 15, 23 | `command` selects the installed GNU Make executable. |
| 8, 16, 24 | `args` supplies one argument, either `debug`, `release` or `clean`. This is the word you would put after `make` in a terminal. |
| 9, 17 | `$gcc` recognizes GCC's diagnostic format and puts clickable file and line references in the Problems panel. |
| 10 | Group Debug with build tasks and make it the default for **Ctrl+Shift+B**. |
| 18 | Release belongs to the build group and is available by explicit selection. |
| 25 | Clean has no compiler output to interpret, so its matcher list is empty. |
| 11, 19, 26–28 | End the three tasks, then the list and the file. |

### .vscode/launch.json

This file explains what **F5** does. The important connection is that line 8 names the task that builds the executable on line 9.

| Lines | Meaning |
| --- | --- |
| 1–4 | Open the file, select debug format `0.2.0`, begin the configurations list and open its only entry. |
| 5 | `name` is the menu label, Debug Sambubu Arena. |
| 6 | `cppdbg` selects the Microsoft C/C++ debug adapter for GDB. |
| 7 | `launch` requests a new game process. |
| 8 | `preLaunchTask` first runs `Build Debug` from the tasks file. If it fails, cancel the launch to avoid running a stale executable. |
| 9 | `program` points to the exact output from Makefile line 10. VS Code expands `${workspaceFolder}` to the project folder. |
| 10 | `cwd` sets the game's working directory. A future relative asset path such as `assets/map.txt` starts here. |
| 11 | `MIMode` tells the adapter to communicate using GDB's machine interface. |
| 12 | `miDebuggerPath` selects the installed GDB executable. |
| 13–15 | Open the startup command list, request readable displays of supported types such as `std::string`, then end the list. `ignoreFailures` lets debugging proceed if that optional display feature fails. |
| 16–18 | Close the entry, list and file. |

Once the arena builds, set a breakpoint inside `SetAction::chooseActionSet`. Press **F5**, enter the names in the terminal and inspect `remainingActions`. Step over a line with **F10** and watch how the counter changes when an action is accepted.

### .vscode/c_cpp_properties.json

This file tells IntelliSense how to read your source for completion and editor diagnostics. Choose the active profile with **C/C++: Select a Configuration** in the Command Palette. The selected profile is independent of the build task.

| Lines | Meaning |
| --- | --- |
| 1–3 | Open the file, select configuration format 4 and start the profile list. |
| 4, 11 | Begin the two profiles. |
| 5, 12 | Name them Linux Debug and Linux Release. |
| 6, 13 | The editor queries the same G++ driver used by Make for system headers and predefined macros. |
| 7, 14 | Use C++26 for editor analysis. The compiler gets its own `-std=c++26` from Makefile line 2. |
| 8, 15 | The two include directories mirror `-I.` and `-Iinput_validation`. |
| 9, 16 | Mirror the corresponding Debug or Release macro so the editor can interpret conditional compilation. |
| 17 | Query G++ with `-O2` in Release so optimization-related predefined macros match the build. |
| 10, 18–20 | End each profile, then the list and the file. |

### .gitignore

Git reads these patterns when deciding which untracked paths to ignore. An initial slash anchors a pattern at this project root.

| Line | Meaning |
| --- | --- |
| 1 | Ignore the generated `build/` directory and its contents. |
| 2–3 | Ignore older root executable names `test` and `test_release`. |
| 4 | Ignore the C++ extension's browse database and files sharing its prefix. |
| 5 | Ignore the old Chapter 11 executable preserved at `backups/test`. The configuration archive remains eligible for version control. |

## When you return to the advanced setup

The archive contains the previous Makefile, three VS Code files, original ignore rules and the advanced guide. Preview its contents with `tar -tzf backups/advanced-config.tar.gz`. The letters mean list, gzip compression and archive filename.

To study the old files alongside the simple ones without overwriting the active configuration, use an empty folder inside the project.

```bash
mkdir advanced-review && tar -xzf backups/advanced-config.tar.gz -C advanced-review
```

Here `mkdir` creates the folder and fails if it already exists. The `&&` then prevents accidental re-extraction. The `x` requests extraction and `-C` chooses the destination. When you want to switch back, save your current configuration first, then copy the reviewed Makefile and three JSON files back together. The old guide and the old tasks use the same `MODE=...` command syntax.
