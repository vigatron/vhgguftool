# vhgguftool

[![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)](https://isocpp.org/)
[![CMake](https://img.shields.io/badge/CMake-3.16+-green.svg)](https://cmake.org/)
[![License](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Version](https://img.shields.io/badge/Version-0.2.2-orange.svg)](https://github.com/vigatron/vhgguftool/releases)
[![Author](https://img.shields.io/badge/Author-V01G04A81-blue.svg)](https://github.com/vigatron)
[![Date](https://img.shields.io/badge/Date-2026--12--29-brightgreen.svg)]()

**Tool name** `vhgguftool`

Author : V01G04A81 Viktor Glebov
Source code : https://github.com/vigatron/vhgguftool
License : MIT

A tool for analyzing `.gguf` files (GGUF v2/v3) and extracting raw data from them.
It runs either as a console (CLI) tool or as a graphical (Qt6 Widgets) application.
The graphical interface is started with the `-gui` option, or automatically when no
CLI command is given.

`vhgguftool` works with a model file in read-only mode: it never modifies the source
`.gguf` file and only writes the data you explicitly ask it to extract.

- Version: `0.2.2` (pre-1.0)
- Standard: C++17, CMake >= 3.16
- GUI: Qt6 Widgets, required both at build time and at run time (the executable always
  creates a `QApplication`, even for pure CLI commands)
- External dependencies: Qt6 Widgets, three read-only git submodules under
  `src/extmods/`, and the optional external `pushk2` binary used by the GUI tensor
  packer


## Metainfo and Tensors Info

![img](docs/vhgguftoolpic.png)


## BF16 tensor compression with the PushK archiver

The [PushK](https://github.com/vigatron/pushk/tree/main/pushk) archiver (`pushk2`, version 0.1.0 preview) is used for lossless (bit-exact) BF16 tensor compression in the GUI.


The current compression results are preliminary: in tests on Qwen3.5 BF16 weight
vectors the compressed size is about 75–77% of the original size
(`Ratio %` = compressed / original × 100, the Pack Tensors tab). For the next
PushK release a remaining size of 60–70% is targeted, together with a configurable
compression level that trades compression ratio against decompression speed:

- **Maximum compression** — predefined codebooks (static tables) and a richer
  stream format yield a higher compression ratio, at the cost of a more complex
  decoder.
- **FPGA-friendly representation** — a simplified stream layout optimized for
  real-time decompression in hardware (FPGA): sustained streaming decode that
  keeps pace with the inference pipeline's weight-consumption rate, with
  deterministic latency (stall-free weight feed).

![img](docs/scr.png)




## Command-line parameters

### General parameters and information display

| Parameter | Type | Default | Description |
|-----------|------|---------|-------------|
| `-model-file` | File | — | Path to the `.gguf` model file. **Required** for every CLI command except `--help` and `--version`; optional in GUI mode |
| `-show-model-info` | Flag | off | Show general model information (Summary) |
| `-show-metadata-list` | Flag | off | Show Meta Info sections |
| `-show-tensors-list` | Flag | off | Show tensor parameters |
| `-show-all` | Flag | off | Show all information in detail: model-info, metadata-list, tensors-list |
| `-format` | String | `text` | Output format: `text` or `json` (*reserved*) |
| `-gui` | Cmd | — | Launch the graphical interface (Qt6 Widgets) |
| `--help` | Cmd | — | Show the command list and exit |
| `--version` | Cmd | — | Show program version and exit |

`-show-all` sets `-show-model-info`, `-show-metadata-list` and
`-show-tensors-list` at once; individual flags can be combined freely, so the
output order is always: model info → metadata → tensors.

### Graphical mode

The graphical interface is started when `-gui` is passed or when **no CLI command is
given at all**. In GUI mode `-model-file` is optional: the window opens with empty
views, and a model can be loaded later from the "Load Model ..." menu entry. When
`-model-file` is provided in GUI mode, the model is loaded at startup. The status bar
shows the model file name (without path), the number of metadata entries and the
number of tensors.

### Meta Info extraction

| Parameter | Type | Default | Description |
|-----------|------|---------|-------------|
| `-cmd-extract-metadata` | Cmd | — | Extract a Meta Info entry value |
| `-param-meta-key` | String | — | Exact name of the Meta Info key to extract |
| `-save-meta-file` | File | `meta_dump.bin` | Output file for the extracted Meta Info value |

The key must exist in the file (exact, case-sensitive match), otherwise the
command fails.

### Tensor extraction

| Parameter | Type | Default | Description |
|-----------|------|---------|-------------|
| `-cmd-extract-tensordata` | Cmd | — | Extract tensor data |
| `-param-tensor-name` | String | — | Exact tensor name to extract (e.g. `token_embd.weight`) |
| `-param-tensor-laynum` | Int | `0` | Starting layer (accepted range `0..131072`) |
| `-param-tensor-laycnt` | Int | `1` | Number of layers to extract, `0` = all remaining layers (accepted range `0..131072`) |
| `-param-tensor-only-s` | Flag | off | Keep only the BF16 sign bit of each 16-bit word |
| `-param-tensor-only-e` | Flag | off | Keep only the BF16 exponent bits of each 16-bit word |
| `-param-tensor-only-m` | Flag | off | Keep only the BF16 mantissa bits of each 16-bit word |
| `-save-tensor-file` | File | `tensor_dump.bin` | Output file for the extracted tensor data |

Only one command (`-cmd-extract-metadata` or `-cmd-extract-tensordata`) is executed
per run; when both are given, the metadata command wins.

The `-param-tensor-only-s/-e/-m` flags are mutually exclusive (passing more than one
is an error). When one of them is set, tensor data is read as 16-bit words and only
the selected BF16 field (sign / exponent / mantissa) is written out, one byte per
value; without any of them the raw tensor data bytes are written as-is. These flags
apply only to 16-bit element types (BF16/F16).


## External Dependencies

External libraries under `src/extmods` are included as read-only Git submodules and
are never modified by this project:

| Library | Version | Repository | Purpose |
|---------|---------|------------|---------|
| `vhlibplatform` | 0.5.0 | https://github.com/vigatron/vhlibplatform | Base types (`verr`, `u8/u32/u64`), error reporting, bit helpers |
| `vhlibargs` | 0.2.1 | https://github.com/vigatron/vhlibargs | Command-line parser (`VHCmdLineParser`) |
| `vhlibfsys` | 0.1.2 | https://github.com/vigatron/vhlibfsys | Binary file I/O (`VHFile`) |

The `vhlibsvg` submodule entry is commented out in `CMakeLists.txt` and is currently
not used.

Additional external components that are **not** vendored as submodules:

| Component | Type | Purpose |
|-----------|------|---------|
| Qt6 Widgets | System/Qt installation (build and runtime dependency) | Graphical interface and `QApplication` startup for the executable |
| `pushk2` | External executable, not bundled (optional, runtime for GUI tensor packing) | Compresses BF16 tensor parts into `.pushk` containers; see https://github.com/vigatron/pushk/tree/main/pushk |


## Features

Information display:

- General model information (Summary): GGUF version, tensor count, alignment,
  data section start, file size.
- Meta Info (metadata) list: key, value type, entry offset in the file, entry size
  and the value (for scalar and string types).
- Tensors list: name, shape, GGML type, offset inside the data section, absolute
  file offset and data block size in bytes (the GUI shows the size as a compact
  "smart" string, e.g. `1K`, `5M`, `3G`).
- Graphical interface (Qt6 Widgets) with three tabs: **Meta Info**, **Tensors** and
  **Pack Tensors**. The menu allows loading another model without restarting the
  application, and the status bar shows the model file name, metadata count and
  tensor count. Both Meta Info and Tensors trees show type codes with a
  human-readable name (metadata `STRING (8)`, tensors `BF16 (30)`). The tensors tree
  supports sorting by `Name`, `Type` and `BlockSize` (click a column header).
- BF16 tensor packing in the GUI (**Pack Tensors** tab): lists 2D BF16 tensors with
  checkboxes and columns `#`, `Name`, `Shape`, `ArraySize`, `Parts`, `Smartsize`,
  `Packed Size` and `Ratio %`. A **Part Size** selector offers `256`, `512`, `1024`
  and `2048` elements (default `512`). Pressing **Pack** opens a separate
  **GGUF Pack Process** window with an output folder selector, `Start` / `Stop` /
  `Close` buttons, a log view and progress bars. On `Start` the output folder is
  cleared and each selected tensor is split into parts, saved as raw `.bf16` files
  under `<outputFolder>/<tensorName>/original/` and compressed with `pushk2` into
  `<outputFolder>/<tensorName>/compressed/` as `.bf16.pushk` files. After packing,
  the `Packed Size` and `Ratio %` columns are filled in. The process requires the
  external `pushk2` binary (searched in `PATH`, `$HOME/bin/pushk2`,
  `$HOME/bin/pushk2/pushk2` and the current directory). See
  [`docs/extraction_packing.md`](docs/extraction_packing.md) for details.

Data extraction to a user-specified file:

- A single Meta Info entry value (raw value bytes).
- Tensor data, entirely or partially (layer range), for rank-1 and rank-2 tensors,
  as raw bytes (e.g. BF16/F16 16-bit words).



## How it works

Every run creates a `QApplication` and the main window. The model file is read at
startup when `-model-file` is provided; in GUI mode it is read again on every
"Load Model ..." action. CLI commands are executed during window construction:

1. Open the `.gguf` file (`-model-file`).
2. Parse and validate the header: `GGUF` magic, version (only 2 and 3 are
   supported), tensor count and metadata count (each must be ≤ 1 000 000).
3. Parse all metadata entries. If `general.alignment` is present, its value
   becomes the data alignment (default is 32).
4. Parse all tensor descriptors (name, rank ≤ 4, dimensions, GGML type, relative
   offset).
5. Calibrate: compute `data_start = align_up(current_position, alignment)` and read
   the file size.
6. Execute the requested display / extraction commands.

Because the whole structure is parsed anyway, any error in the container layout
(e.g. an unsupported metadata type) is reported before any request is served.

## Building

See [`docs/build.md`](docs/build.md) for requirements, submodule initialization and
build instructions.

## Output modes

- **`text`** (default) — human-readable text output to the console.
- **`json`** — JSON output (*reserved / not supported yet*). The option is accepted
  for forward compatibility with a future MCP/JSON mode, but currently the output
  format is always text.

Select the mode with `-format text|json`. The option is parsed by the CLI but not
used by the application yet, so every value currently produces text output.

## Output format

### Model info (`-show-model-info`)

```
GGUF version: 3
Tensors: 335
Alignment: 32
Data start: 10962496
File size: 1557662528
```

- `Alignment` — value of `general.alignment` metadata, or 32 if absent.
- `Data start` — absolute file offset of the tensor data section (descriptors end,
  aligned up to the alignment).
- `File size` — size of the `.gguf` file in bytes.

### Meta Info list (`-show-metadata-list`)

```
*** META-Data Dump ***

KEY: general.architecture TYPE: 8 OFFSET: 24 SIZE: 46 VAL: qwen35
KEY: general.base_model.count TYPE: 4 OFFSET: 379 SIZE: 40 VAL: 1
KEY: qwen35.rope.freq_base TYPE: 6 OFFSET: 1005 SIZE: 37 VAL: 1e+07
KEY: general.tags TYPE: 9 OFFSET: 632 SIZE: 62 VAL: array<8>[1]
```

Columns:

- `KEY` — metadata key name.
- `TYPE` — GGUF value type code (see [GGUF type codes](#gguf-type-codes)).
- `OFFSET` — absolute offset of the entry start in the file (the key length prefix).
- `SIZE` — total size of the entry in bytes (key + type + value).
- `VAL` — value: numbers, `true`/`false`, string contents, or
  `array<element_type>[count]` for arrays. Array elements themselves are skipped
  while parsing and are not printed.

If a file has no metadata entries, `(no metadata entries)` is printed.

### Tensors list (`-show-tensors-list`)

```
*** Tensors Info Table ***

token_embd.weight
  shape=[1024, 248320]
  ggml_type=30
  tensor_offset=0
  file_offset=10962496 xa74640
  block_size=508559360
```

Fields per tensor:

- `shape` — dimensions in GGML order (`ne[0]` first, i.e. the fastest-varying
  dimension).
- `ggml_type` — GGML type code (30 = BF16, 0 = F32, 1 = F16, quantized types
  and so on; see `src/mods/gguf/ggml_type.hpp`).
- `tensor_offset` — offset of the tensor data relative to `data_start`
  (as stored in the GGUF file).
- `file_offset` — absolute offset in the file (`data_start + tensor_offset`),
  followed by its hexadecimal form.
- `block_size` — tensor data size in bytes (`elements × type_size`).

Out-of-bounds tensor offsets are rejected with an error instead of being printed.

## Data extraction

### Meta Info extraction

`-cmd-extract-metadata -param-meta-key <key> -save-meta-file <file>` writes the
raw value bytes of the requested metadata entry:

- `STRING` → plain text without the `u64` length prefix (no trailing NUL).
- Scalars (`UINT8` … `FLOAT64`) → the raw little-endian value bytes.
- `ARRAY` → the raw array payload *including* the element-type/count header
  (elements are stored as-is, little-endian).

No conversion or reformatting is performed — the output is exactly the bytes that
follow the entry's type field in the `.gguf` file.

### Tensor extraction

`-cmd-extract-tensordata -param-tensor-name <name> -param-tensor-laynum <from>
-param-tensor-laycnt <count> -save-tensor-file <file>` copies raw tensor data bytes
from the tensor data block:

- A "layer" is `shape[0]` elements (one row of a rank-2 tensor).
- `-param-tensor-laynum` — index of the first layer.
- `-param-tensor-laycnt` — number of layers to copy; `0` means "all remaining
  layers starting from `laynum`".
- Output size = `layers × shape[0] × element_size` bytes; a rank-1 tensor requires
  `-param-tensor-laynum 0` and is always copied as a whole.

Restrictions (the command fails if violated):

- The tensor name must exist (exact, case-sensitive match).
- Tensor rank must be 1 or 2.
- For rank-2 tensors `laynum + laycnt` must not exceed `shape[1]`.
- The whole requested range must be readable; a short read is reported as an error
  and no partial data is written.

No dequantization is performed: quantized tensors are copied as raw bytes, so the
command is intended for `BF16` / `F16` model files (and for inspecting raw
storage layout in general). The `-param-tensor-only-s/-e/-m` flags require a
16-bit element type; with `-param-tensor-only-s` the sign field is additionally
rendered to standard output as a 2D bit-field visualization.

## Usage examples

See [`docs/usage_examples.md`](docs/usage_examples.md).

## Exit codes

| Code | Meaning |
|------|---------|
| `0` | Success (including `--help` / `--version`) |
| `1` | CLI parsing error or missing `-model-file` |
| `2` | Model scan failed (open, header, metadata, tensors or calibration) |
| `3` | Requested command failed (key/tensor not found, read or write error) |

Uncaught C++ exceptions thrown while parsing an invalid container (for example
`GGUF` magic mismatch, unexpected tensor rank, invalid alignment or offset
overflow) are not caught by `main`; the process terminates abnormally (typically
`SIGABRT`, shell exit code `134`) instead of returning a controlled exit code.

Diagnostic messages from the error-reporting helpers are printed to standard
output; the missing `-model-file` message is printed to standard error.

## GGUF type codes

Metadata value types printed in the `TYPE` column:

| Code | Type | Code | Type |
|------|------|------|------|
| 0 | `UINT8` | 7 | `BOOL` |
| 1 | `INT8` | 8 | `STRING` |
| 2 | `UINT16` | 9 | `ARRAY` |
| 3 | `INT16` | 10 | `UINT64` |
| 4 | `UINT32` | 11 | `INT64` |
| 5 | `INT32` | 12 | `FLOAT64` |
| 6 | `FLOAT32` | | |

Tensor `ggml_type` codes follow the GGML enumeration (`ggml_type` in
`src/mods/gguf/ggml_type.hpp`), e.g. `0` = `F32`, `1` = `F16`, `30` = `BF16`,
`12` = `Q4_K`, `39` = `MXFP4`.

## Project structure

The complete file and directory tree is documented in a separate document:
[`docs/project_structure.md`](docs/project_structure.md).

Overview of the main directories:

| Directory | Purpose |
|-----------|---------|
| `src/` | Source code: entry point (`main.cpp`), GGUF core (`mods/gguf/`), CLI (`mods/cli/`, `mods/cmds/`), Qt6 GUI (`mods/gui/`), `pushk2` wrapper (`mods/pushk_caller/`), helper utilities (`mods/misc/`, `mods/texttools/`), icon database (`iconsdb/`) |
| `src/extmods/` | External git submodules (read-only): `vhlibplatform`, `vhlibargs`, `vhlibfsys` |
| `docs/` | Documentation: `build.md`, `extraction_packing.md`, `project_structure.md`, `usage_examples.md` |
| `models/` | Test `.gguf` models (git-ignored symlinks and configs) |
| `modelsdata/` | Reference dumps for regression checks |
| `scripts/` | Helper scripts for manual testing |
| `icons/` | Original SVG icons (Feather Icons, MIT) |
| `extracted/`, `results/`, `tmp/` | Temporary and output directories |

## Limitations

- `json` output mode is reserved and not implemented yet; all output is text.
- Array values in the metadata list are shown as `array<type>[count]` without
  elements.
- Metadata extraction returns raw bytes, not converted values; for arrays the
  element-type/count header is included.
- Tensor extraction supports only rank-1 and rank-2 tensors, does not dequantize,
  and copies raw data bytes; the BF16 field flags apply only to 16-bit element
  types.
- `-param-tensor-laycnt 0` means "all remaining layers starting from `laynum`";
  a rank-1 tensor requires `-param-tensor-laynum 0` and ignores `laycnt`.
- Only one command is executed per run; display flags can be combined with only
  one extraction command in practice.
- The GUI **Pack Tensors** tab requires the external `pushk2` executable, handles
  only 2D BF16 tensors, and clears the selected output folder before packing; the
  **Test** button in Pack Control is not wired to any action yet.
- `src/mods/cmds/cmd_show_signs_map` / `src/mods/misc/visual` contain experimental
  helpers that are not wired to the command line yet.
- The built-in `--help` text for `-show-tensors-list` currently says
  "show all information in detail"; the actual behavior is documented above
  (tensor list only).

## License

This project is licensed under the MIT License. See the `LICENSE` file for details.

### Third-party assets: icons

The GUI uses built-in SVG icons sourced from
[Feather Icons](https://github.com/feathericons/feather), which are distributed
under the [MIT License](https://github.com/feathericons/feather/blob/master/LICENSE).
The SVG files are packed into `src/iconsdb/vhiconsdb.cpp` by the generator script
`scripts/generate_icons.py` and exposed through the `VHIconsDB` class by icon id
(e.g. `layers`, `type`, `package`). No modifications were made to the original
icon designs; they are embedded as-is in the application binary.

Copyright 2026 V01G04A81
