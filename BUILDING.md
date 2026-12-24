# Building and debugging Turn Based Arena

Start with the three commands in **First experiment**. They work even while the combat code is unfinished. Then follow one source file through the compiler, Make, and VS Code.

[First experiment](#first-experiment) · [Current diagnostics](#what-currently-stops-the-arena-build) · [Makefile and flags](#read-the-makefile-from-top-to-bottom) · [VS Code and Git](#vs-code-and-git) · [Terminal reference](#terminal-reference) · [Verification](#what-was-verified)

## First experiment

Open the project folder in VS Code. In its integrated terminal, run these from the folder containing `Makefile`.

```bash
make build/debug/combat_system/confirm_action.o
cat build/debug/combat_system/confirm_action.d
make build/debug/combat_system/confirm_action.o
```

1. The first command asks for one object file. Make compiles it if needed. You can work on this part of the arena even when `main.cpp` fails.
2. `cat` prints the text of GCC's dependency file. Find `input_validation/input_functions.h` in that list. The compiler found this header even though the include in `confirm_action.cpp` only spells `"input_functions.h"`.
3. The second Make invocation should say the object is up to date. If the first one said that too, you already had a current build of this file.

Now predict which of the next two commands prints a compiler invocation.

```bash
make -n -W input_validation/input_functions.h build/debug/combat_system/confirm_action.o
make -n -W random.h build/debug/combat_system/confirm_action.o
```

`-n` shows the commands without running these recipes. `-W path` tells Make to pretend that file has just changed. The first command schedules a recompile. The second reports the object is current because this translation unit never includes `random.h`. Neither command changes a header or its timestamp. This is the core of incremental compilation.

## What you have installed

| Command | Observed version | Job |
| --- | --- | --- |
| `gcc --version` | 15.2.0, Ubuntu 15.2.0-16ubuntu1 | Check the GCC toolchain. |
| `g++ --version` | 15.2.0, same Ubuntu build | Compile C++ and automatically link the usual C++ runtime libraries. |
| `make --version` | GNU Make 4.4.1 | Read rules, compare files and run only the required commands. |
| `gdb --version` | GNU GDB 17.1, Ubuntu 17.1-2ubuntu1 | Run a program under debugger control and inspect its state. |

`command -v g++` prints the path Bash would use. The project selects `/usr/bin/g++`, `/usr/bin/make` and `/usr/bin/gdb` explicitly. The installed Microsoft C/C++ extension is 1.35.6. GCC accepted `-std=c++26` and reported `__cplusplus` as `202400L`. This is a draft C++26 mode. Individual language and library features can still be incomplete.

## Project map

| Location | Role |
| --- | --- |
| `main.cpp` | Defines `main` and the game loops. |
| `combat_system/` | Combat calculations and action selection. Two source files and two headers. |
| `states/` | Character classes and player input. Two source files and one header. |
| `input_validation/` | Reading values and validating input. Two source files and two headers. |
| `constexpr_values/` and `random.h` | Three headers with constants and one header with random-number helpers. |
| `Makefile` | The build instructions for both the terminal and VS Code. |
| `.vscode/` | Three JSON files for tasks, debugging and editor analysis. |
| `build/` | Generated outputs, separated into `debug`, `release` and `sanitize`. |
| `test` | An older standalone executable. None of the current tasks runs or replaces it. |

### From a declaration to a running game

Imagine `main.cpp` calling `SetAction::chooseActionSet`. Its declaration in `combat_system/confirm_action.h` gives the compiler the namespace, parameter types and return type. Its definition in `combat_system/confirm_action.cpp` supplies the function body.

1. **Preprocessing** expands the includes and applies macros for one `.cpp` file. The result is a translation unit. Header guards prevent duplicate inclusion within that translation unit. They do not share declarations across separate translation units.
2. **Compilation and assembly** turn that unit into an object file such as `build/debug/main.o`. It can contain a reference to a function whose implementation lives elsewhere. A separate compilation produces `build/debug/combat_system/confirm_action.o`.
3. **Linking** combines all seven objects and the required libraries. The linker resolves the call to the matching definition. A missing definition can give an “undefined reference” here even though every source file compiled.
4. **Running** starts the executable. Only now can you observe a wrong turn order, inspect a local variable in GDB or trigger an instrumented runtime check.

A header with an `inline constexpr` value can affect every translation unit that includes it. If you change `defaultHealth`, the compiler may need to replace a value embedded in several object files. Relinking the old objects alone would preserve the old value.

## What currently stops the arena build

Run `make -k MODE=debug` to see diagnostics from independent source files in one pass. `-k` means keep going where possible. Make still fails if any required step fails. A plain `make` may stop after the first failing file.

| Location | GCC diagnostic | Why it happens |
| --- | --- | --- |
| `main.cpp` lines 23–28 | Six instances of `-Wunused-variable` | `playerAura1/2`, `playerStamina1/2` and `playerRank1/2` are initialized but their values are never used. The rank update is commented out. |
| `combat_system/combat_actions.cpp` line 27 | `-Wignored-qualifiers` | `defaultAura` is declared `inline constexpr auto` with `100u`. Its declared type is `const unsigned int`. For that unparenthesized name, `decltype` preserves the declared type. Casting to a scalar value cannot preserve this top-level `const` on the result. Plain `auto aura` would also deduce a mutable value. |
| Same file, lines 33 and 36 | Two instances of `-Wfloat-conversion` | `0.2` is a `double`. The compound assignment adds in floating point, then converts the result back to `unsigned int`. A fractional part could be lost. |

For the last two diagnostics, decide how the game should award aura. If a future maximum is 103, 20% is 20.6. Should the player get 20, 21 or a stored fractional amount? This decision determines the arithmetic and type. At the current maximum of 100, GCC can evaluate the simple product on line 30 as exactly 20. The compound assignments also depend on a changing value.

`-Werror` promotes all nine warnings to build errors. All three builds stop before linking. No warning was disabled and no game source was edited. Further errors are possible once the linker can run. When reading output, start at the earliest relevant `file:line:column` diagnostic. The later `make: ***` line identifies the failed target.

## Read the Makefile from top to bottom

### Lines 1–12 · Names and lists

`#` starts a comment. `.DEFAULT_GOAL := all` makes `make` equivalent to `make all`. `.DELETE_ON_ERROR:` asks Make to remove a target if its recipe fails after changing the file. This protects future builds from a partially written output. A failed compilation can still leave an older executable on disk. Use `&&` when building and running to avoid launching stale code.

| Syntax | Meaning in this project |
| --- | --- |
| `:=` | Expand the right side now and store its result. `CXX` holds the C++ driver path. |
| `?=` | Supply a default only if the variable is undefined. `CXXSTD` defaults to `c++26` and `MODE` to `debug`. |
| `+=` | Append more options to the existing list. |
| `$(MODE)` | Substitute the value of the named Make variable. `BUILD_DIR` becomes `build/debug` by default. `TARGET` names the executable inside it. |
| `$(wildcard ...)` | Expand the four patterns into the list `SOURCES`. Each `*` matches within one directory. |
| `$(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SOURCES))` | Replace the matching suffix and prefix the build directory for each source. `%` stands for the matching stem, including any subdirectory. |
| `$(OBJECTS:.o=.d)` | Replace the object suffix with the dependency suffix to form `DEPS`. |

For example, `states/player.cpp` gives `build/debug/states/player.o` and `build/debug/states/player.d`. Keeping the directory prevents a name collision if another subsystem also has a `player.cpp`.

Adding `states/inventory.cpp` takes no Makefile edit. If you add `physics/motion.cpp`, add `physics/*.cpp` to `SOURCES`. `constexpr_values/` contains headers only. A second source with its own `main` would need a separate executable target, so keep future tests with their own entry point outside the four source patterns.

### Lines 14–35 · Options and modes

`CPPFLAGS` holds preprocessor settings. Here CPP means the C preprocessor used for C++ as well. `CXXFLAGS` holds C++ compiler options. `LDFLAGS` holds link-time options, and `LDLIBS` is reserved for libraries placed after the objects that reference them. A backslash at the end of a Makefile line continues the same assignment on the next line.

`ifeq` compares text while Make reads the file. Only the matching mode contributes flags. `else ifeq` checks another mode, `else` catches a typo, `$(error ...)` stops Make with an explanation, and `endif` closes the decision. This happens before the game is compiled.

#### Flags shared by all modes

| Option | Effect and reason |
| --- | --- |
| `-I.` | Search the project root for headers. The dot means the current working directory. This resolves includes such as `"constexpr_values/action_states.h"` from a nested source. |
| `-Iinput_validation` | Also search that directory. For a quoted include GCC searches beside the including file first, then the configured search paths. The old root-only setting could not resolve the short include in `combat_system/confirm_action.cpp` line 3. |
| `-std=c++26` | Select GCC's ISO C++26 language mode. The Makefile builds this option from `CXXSTD`. |
| `-pedantic-errors` | Treat required standard diagnostics and certain other conformance problems as errors. It cannot prove a program is portable or free of undefined behavior. |
| `-Wall` | Enable a broad group of common diagnostics, including unused local variables. More warnings exist outside this group. |
| `-Wextra` | Enable additional checks, including ignored type qualifiers in cases like the aura cast. |
| `-Weffc++` | Apply selected Effective C++ design checks. You will encounter more of these as you start classes, constructors and copying. Some express style preferences. |
| `-Wconversion` | Warn when implicit conversions might change values, such as a floating-point result going into an integer. |
| `-Wsign-conversion` | Warn about implicit changes of signedness. For example, mixing a negative damage adjustment with unsigned health can produce a very large positive number. |
| `-Werror` | Turn enabled warnings into errors. All three builds enforce the same warning policy. |
| `-Wshadow` | Warn when a declaration hides another name, such as an inner `roundCounter` hiding the outer one. |
| `-fdiagnostics-color=auto` | Let GCC decide when to color diagnostics. This keeps redirected logs free of forced terminal escape codes. |

#### What changes in each mode

| Mode | Additional switches | Best use |
| --- | --- | --- |
| Debug | `-ggdb -O0 -D_GLIBCXX_ASSERTIONS` | Step through a turn, inspect the stack and watch values. |
| Release | `-O2 -DNDEBUG` | Check optimized behavior and measure performance. |
| Sanitize | Debug switches plus `-fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all` | Exercise input handling, arithmetic and object lifetimes with runtime diagnostics. |

- `-ggdb` emits debugging information for GDB, including source locations and information about variables. It does not launch a debugger.
- `-O0` uses optimization level zero. Source-level stepping is usually easier. `-O2` enables a broad set of optimizations. Variables can disappear and instructions can be reordered. Measure frame times in Release once you have a game loop.
- `-DNAME` defines a macro before preprocessing. `_GLIBCXX_ASSERTIONS` enables extra checks in selected GNU standard-library operations. `NDEBUG` disables the standard `assert` macro. It does not disable `static_assert` or the compiler warnings. Keep necessary work outside `assert` because even the argument expression can disappear in Release.
- `-fsanitize=address,undefined` inserts checks when compiling. Passing it again at link time brings in the runtime libraries. AddressSanitizer can catch an out-of-bounds memory access or some dangling-pointer uses. UndefinedBehaviorSanitizer can catch signed overflow and integer division by zero. The program must execute the affected path.
- `-fno-omit-frame-pointer` asks GCC to retain stack frame pointers where possible, helping diagnostic stack traces. `-fno-sanitize-recover=all` requests termination on the first detected error for enabled checks that support recovery.

**Arena example.** Unsigned health of 5 minus unsigned damage of 15 wraps under the language rules. UBSan can stay silent. A test that checks whether lethal damage leaves zero health is still necessary. In a game engine, sanitizers and tests answer different questions.

### Lines 37–67 · Rules and recipes

A rule names a target followed by its prerequisites. An indented command is a recipe. Use an actual tab to indent a recipe in this file. Make checks prerequisites before it decides whether to run the recipe. A missing target or a newer normal prerequisite usually means work is required.

1. `.PHONY: all clean FORCE` declares three names that represent actions or control signals. A file named `clean` cannot prevent cleaning. `all: $(TARGET)` requests the executable for one mode.
2. `COMPILE` assembles the shared compilation command. `LINK` assembles the link command including the current object list. These assignments only build strings.
3. `compile.cmd` and `link.cmd` are small text records inside each mode directory. `$(file <...)` reads the previous command, returning an empty string if the file is absent. `ifneq` means “if unequal.” When a command changes, a rule adds `FORCE` as a prerequisite of that record. Since `FORCE` is phony, Make refreshes the record. Otherwise it keeps the old timestamp.
4. `@mkdir -p $(@D)` creates the output directory and any missing parents. `-p` also accepts an existing directory. `@` hides the command during a normal build. `$(@D)` expands to the target's directory.
5. `printf '%s\n' '...' > $@` writes the command as one line into the target. `%s` prints a string, `\n` adds a newline, and `>` redirects output, replacing the file's contents. `$@` is the complete current target path. The records contain text for comparison, never a script to run.
6. The executable depends on every object, the Makefile and the link record. Make passes only the object files, flags and libraries to `g++`. A changed link record triggers a new link even if a source disappeared and all remaining objects are old.
7. The pattern rule for `$(BUILD_DIR)/%.o` takes the matching `%.cpp`, the Makefile, the compile record and the matching `.d`. `$<` is the first prerequisite, the source. When flags change, the compile record changes and objects in that mode rebuild. A Makefile edit also causes a conservative rebuild.

For example, when Make builds `states/player.cpp` in Debug, the final part of the command expands to the following.

```bash
-MMD -MP -c states/player.cpp -o build/debug/states/player.o
```

This is a fragment of the `g++` command. `-c` stops after producing an object. `-o` names the output file. In the link recipe there is no `-c`, so `-o` instead names the complete executable. `-MMD` records user header dependencies during compilation, including indirect includes, while omitting system headers. `-MP` adds empty rules for headers so an outdated dependency list can tolerate a removed header while regenerating. If the code still includes a missing header, GCC still reports an error.

### Lines 69–74 · Cleaning and header tracking

`make clean` runs `rm -rf build`. `-r` removes the directory tree recursively and `-f` suppresses prompts and accepts an absent directory. **It deletes outputs for all modes.** Keep hand-written files outside `build/`. Run cleaning and rebuilding sequentially with `make clean && make`.

`$(DEPS):` gives dependency files an empty rule. GCC creates each one while compiling its object. Pairing this rule with the object's `.d` prerequisite lets a missing dependency file trigger regeneration even when the object still exists. `-include $(DEPS)` reads the generated rules and tolerates missing files on the first build.

For example, GCC recorded the following dependencies, shown here on one line.

```makefile
build/debug/combat_system/confirm_action.o: combat_system/confirm_action.cpp combat_system/confirm_action.h constexpr_values/action_states.h input_validation/input_functions.h
```

Make combines those prerequisites with the pattern rule. It can tell which objects need new machine code without understanding a single C++ statement.

## VS Code and Git

### `.vscode/tasks.json` · What to execute

`version` selects the task file format, here `2.0.0`. Each entry in `tasks` has a `label` that appears in the menu. `type: process` runs the named `command` directly with the entries in `args` as separate arguments. `options.cwd` sets the working directory. `${workspaceFolder}` expands to the folder opened in VS Code. Open the arena root so that relative include paths work as expected.

| Task | Terminal equivalent |
| --- | --- |
| Build Project (Debug) | `make MODE=debug` |
| Build Project (Release) | `make MODE=release` |
| Build Project (Sanitize) | `make MODE=sanitize` |
| Run Project (Sanitize) | `make MODE=sanitize && ./build/sanitize/turn_based_arena` |
| Clean Project | `make clean` |

`group` identifies build tasks. Debug has `kind: build` and `isDefault: true`, so **Ctrl+Shift+B** builds Debug. Use **Ctrl+Shift+P** and choose **Tasks: Run Task** to pick any task. The GCC `problemMatcher` converts compiler output into clickable entries in Problems. An empty array on Clean and Run leaves their output in the terminal.

The new Run task uses `dependsOn` to build Sanitize before starting the game. It runs in a terminal so you can type player names and actions and read sanitizer reports without launching GDB. A build by itself executes none of the game code.

### `.vscode/launch.json` · How F5 starts a debug session

| Setting | Meaning |
| --- | --- |
| `version: 0.2.0` and `configurations` | Debug configuration format and the list of available sessions. |
| `name`, `type: cppdbg`, `request: launch` | The Run and Debug menu name, the Microsoft C/C++ debug adapter and a request to start a new process. |
| `preLaunchTask` | Runs the task whose label exactly matches `Build Project (Debug)`. If the build fails, cancel instead of choosing to debug an old binary. |
| `program` | Selects `build/debug/turn_based_arena` below the workspace folder. This matches the Makefile output. |
| `args: []` and `environment: []` | No extra command-line arguments or environment overrides. Keyboard input still goes through the terminal. |
| `cwd` and `externalConsole: false` | Start in the project root and use the integrated terminal on Linux. A future relative asset path such as `assets/map.txt` will start at the root. |
| `stopAtEntry: false` | Run until a breakpoint, signal or exit. Set a breakpoint before pressing F5 if you want to stop immediately. |
| `MIMode: gdb` and `miDebuggerPath` | Communicate with `/usr/bin/gdb` through its machine interface. |
| `setupCommands` | `description` explains the command. `text` sends `-enable-pretty-printing` to request readable displays for supported library types, and `ignoreFailures: true` lets startup continue if this optional step fails. |

**First debugging exercise after the game compiles.** Set a breakpoint in `SetAction::chooseActionSet` at the first check of `remainingActions`. Press **F5**, enter the names, then inspect `remainingActions` and `restrictedActions`. Use **F10** to step over a call, **F11** to step into it and **Shift+F11** to return to its caller. Follow one accepted action through `playerActionSet |= ActionState::attack` and `--remainingActions`. Check how the bitset and counter change together.

The terminal equivalent starts with `gdb ./build/debug/turn_based_arena`. At the GDB prompt, enter these commands one at a time.

```text
break SetAction::chooseActionSet
run
print remainingActions
backtrace
next
continue
quit
```

`break` sets a breakpoint. `run` starts the game, so supply its input until the breakpoint is reached. `print` evaluates an expression in the current stack frame. `backtrace` shows the callers. `next` steps over the current source line. `continue` resumes execution. `quit` leaves GDB. Use **Ctrl+C** to interrupt a running game before entering another GDB command if needed.

### `.vscode/c_cpp_properties.json` · What the editor understands

The C/C++ extension reads this file for completion, navigation and diagnostics. Make reads its own flags. Changing the selected editor configuration does not change the default build task or F5.

- `version: 4` identifies this configuration format. The three `name` entries identify Linux Debug, Linux Release and Linux Sanitize. Use **C/C++: Select a Configuration** in the Command Palette to switch between those profiles.
- `includePath` mirrors `-I.` and `-Iinput_validation`. The installed extension can query `compilerPath` for standard library paths and predefined macros.
- `compilerArgs` passes `-O2` for Release and `-fsanitize=address,undefined` for Sanitize during compiler queries. These modes affect predefined macros such as `__OPTIMIZE__` and `__SANITIZE_ADDRESS__`. Debug uses the compiler's default unoptimized setting.
- `defines` mirrors `_GLIBCXX_ASSERTIONS` or `NDEBUG`. This helps the editor interpret conditional code.
- `cppStandard: c++26` sets the editor's C++ dialect. `cStandard: gnu23` is for C files. `intelliSenseMode: linux-gcc-x64` selects the Linux, GCC and 64-bit x86 model.

### `.gitignore` · What Git leaves untracked

| Pattern | Effect |
| --- | --- |
| `/build/` | Ignore the root build directory, including executables, objects, dependencies and command records. |
| `/test` and `/test_release` | Ignore those exact root paths used for older binaries. |
| `/.vscode/.browse.VC.db*` | Ignore the C/C++ browsing database and related files while keeping the JSON configurations eligible for version control. |

A leading slash anchors the pattern here to the project root. A trailing slash matches a directory. The star matches filename suffixes. Ignore rules have no effect on files Git already tracks. In a working Git checkout, `git status --short` summarizes changes and `git check-ignore -v build/debug/main.o` identifies the matching ignore rule.

## Terminal reference

Run these commands from `/home/bashar-zahalka/projects/turn_based_arena`. `pwd` prints your current directory. `cd /home/bashar-zahalka/projects/turn_based_arena` takes you to the project.

| Command | When to use it |
| --- | --- |
| `make` | Build Debug by default. This is equivalent to `make MODE=debug` with the normal environment. |
| `make -k -j4 MODE=debug` | See independent errors in one pass with at most four simultaneous jobs. Output order may vary. Each source compiles separately. Linking waits for all required objects. |
| `make MODE=release` | Build the optimized game in its separate directory. |
| `make MODE=sanitize` | Build the instrumented game. |
| `make && ./build/debug/turn_based_arena` | Start the Debug game only after a successful build. `./` starts a path in the current directory and `&&` requires the previous command to succeed. Substitute the corresponding mode and path for Release or Sanitize. |
| `make -n` | Inspect the planned steps. While two source files still fail, expect them to appear again. A dry run may show a link that a real failed build never reaches. |
| `make --trace build/debug/states/player.o` | Ask Make why this one target needs updating. It performs the work if required. Add `-n` for a preview. |
| `make -q build/debug/states/player.o` followed by `echo $?` | Query without building. The shell's `$?` holds the previous exit status. Zero means current, one means work is required and two means an error occurred. |
| `make -B MODE=release` | Force a fresh Release build even when timestamps look current. Useful after a compiler update at the same path or a system header change. |
| `make clean && make` | Remove all generated modes and rebuild Debug. Routine edits should not require this. |

## What was verified

- GCC compiled five of the seven real source files in each mode. The same nine diagnostics blocked the other two. Repeat builds reused all five successful objects. Simulating a change to `input_functions.h` rebuilt `confirm_action.o` and `input_functions.o` among the five. The currently failing `combat_actions.cpp` also includes that header.
- A temporary test executable used the same Makefile, the five compilable units and a small independent entry point. All three modes linked and ran. Mode macros, debug information and both sanitizer libraries were checked. Repeat builds did no work. A test of an indirect include rebuilt exactly its two dependents. Changing compiler flags, removing a source from the link list and losing a dependency file all triggered the expected work.
- Separate controlled failures produced an AddressSanitizer heap bounds report and an UndefinedBehaviorSanitizer signed-overflow report. This restricted environment denied thread tracing. Leak checking was disabled only for temporary test runs after the default run failed during exit. The project keeps its default leak checks.
- GDB loaded symbols, accepted pretty-printing and resolved a breakpoint at the temporary program's `main`. The environment denied `ptrace`, preventing a live debugging session. This restriction does not establish a problem with the desktop installation.
- The JSON files parsed, the installed extension's schemas accepted the IntelliSense and debugger settings, and the task labels, commands and paths matched. VS Code itself was not driven through a live session. Git metadata was unavailable here, so the ignore patterns were tested with temporary Git metadata inside the project. Original C++ file checksums matched after testing.

## As the arena grows

Keep the three modes and the current build system. A useful next addition is a separate test executable for deterministic rules such as damage multipliers, allowed actions and health limits. It should share the game logic objects and have its own `main`. If you later split rendering, physics and gameplay into libraries or start building on another platform, reconsider a build generator and a generated compilation database for editor settings. There is no need to install additional tooling for this setup.

### Reference manuals

- [GNU Make manual](https://www.gnu.org/software/make/manual/make.html) covers rules, automatic variables and command-line switches.
- [GCC warning options](https://gcc.gnu.org/onlinedocs/gcc-15.2.0/gcc/Warning-Options.html), [dependency generation](https://gcc.gnu.org/onlinedocs/gcc/Preprocessor-Options.html) and [instrumentation](https://gcc.gnu.org/onlinedocs/gcc-15.2.0/gcc/Instrumentation-Options.html) explain the compiler switches.
- [GNU C++ library macros](https://gcc.gnu.org/onlinedocs/libstdc++/manual/using_macros.html) describes library assertions.
- [VS Code C/C++ settings](https://code.visualstudio.com/docs/cpp/customize-cpp-settings) covers editor configuration.

