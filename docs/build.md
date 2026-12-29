# Building `vhgguftool`

## Requirements

- CMake ≥ 3.16
- A C++17 compiler (the project is tested with GCC 14)
- Qt6 Widgets — required to build and run the application (the executable always
  creates a `QApplication`, even for pure CLI commands)
- Ninja (optional, but used by default in the reference build)
- Git, for cloning submodules

## Submodules

The project uses three read-only Git submodules under `src/extmods/`:
`vhlibplatform`, `vhlibargs` and `vhlibfsys`. Clone the repository recursively
(or initialize the submodules afterwards):

```bash
git clone --recursive <repository-url> vhgguftool
cd vhgguftool

# if the repository was cloned without submodules:
git submodule update --init --recursive
```

## Configure and build

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The executable is produced as `build/vhgguftool`.

## Build notes

- `CMAKE_EXPORT_COMPILE_COMMANDS` is enabled, so `build/compile_commands.json` is
  generated for IDE/clangd integration.
- The version is defined once in `CMakeLists.txt`
  (`project(... VERSION 0.2.2 ...)`) and is propagated to the code through the
  generated header `generated/version_vhgguftool.h`
  (template: `src/version.h.in`).
- GUI support requires Qt6; configure CMake with `-DCMAKE_PREFIX_PATH` pointing
  to your Qt installation if Qt6 is not found automatically.
- The option `VHGGUITOOL_BUILD_CLI` is `ON` by default and controls the
  application target `vhgguftool` (CLI + GUI in a single executable). Setting
  `-DVHGGUITOOL_BUILD_CLI=OFF` disables that target and builds only the static
  core library `vhgguftool_core`; it does **not** produce a standalone CLI-only
  executable.

## Smoke run

```bash
cd build
./vhgguftool --version
```

To start the graphical interface with a model:

```bash
./vhgguftool -model-file ../models/Qwen3.5-0.8B-BF16.gguf
```

The GUI can be closed normally or terminated with `SIGTERM`.
