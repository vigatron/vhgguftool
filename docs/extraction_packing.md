# Extraction and Packing of BF16 Tensors (VHWidgetGGUFPackProcess)

This document describes how tensor data is extracted from a GGUF model, split into
parts, saved as originals and compressed with `pushk2`. The implementation lives in
the `VHWidgetGGUFPackProcess` class
(`src/mods/gui/wdg_pack_process/`).

## Purpose

The packing process window (`VHWidgetGGUFPackProcess`) performs batch extraction of
the tensors selected by the user: for each selected tensor, its BF16 data is read
from the GGUF file, split into parts of the configured size (`arrsize`), the
originals are saved under `original/`, and each part is compressed with the
`pushk2` utility into `compressed/` with the `.bf16.pushk` extension.

## Participating Classes

| Class | Role |
|-------|------|
| `VHWidgetGGUFPackProcess` | Process log window; coordinates extraction, splitting, saving and compression of tensors; writes progress and status to the log. |
| `VHWidgetGGUFPackTensors` | Source of the tensor list: provides indices of checked tensors through `selectedTensorIndices()` and receives packing statistics through `setPackedInfo()`. |
| `VHWidgetGGUFPackCtl` | Source of packing parameters: `arraysCount()` (part size, `QSpinBox`) and signals `arraysCountChanged()` and `packRequested()`. |
| `VHGGUFModel` | GGUF domain model: provides `ReadTensorContent(idx, from_layer, layers_count)` returning the BF16 array of a tensor and `GetTensor(idx)` returning a descriptor with name and dimensions. |
| `VHGUFFTensor` | Tensor descriptor: `name`, `dims`, `type`, `dim_full_size()`. |
| `VHPushKCaller` | Wrapper around the external `pushk2` binary: `isAvailable()`, `pushk2Path()`, `packFile()`, `unpackFile()`, `lastError()`. |

## UI Overview

- **Pack Tensors** tab (`VHWidgetGGUFPackTensors`): lists only 2D BF16 tensors with
  checkboxes and columns `#`, `Name`, `Shape`, `ArraySize`, `Parts`, `Smartsize`,
  `Packed Size`, `Ratio %`. `Parts` is recalculated when the part size changes.
- **Pack Control** panel (`VHWidgetGGUFPackCtl`): `Part Size` selector with allowed
  values `256`, `512`, `1024`, `2048` (default `512`), plus `Pack` and `Test`
  buttons. The `Test` button is not connected to any action yet.
- **GGUF Pack Process** window (`VHWidgetGGUFPackProcess`): separate top-level
  window with a status label, read-only log view, `Output folder` path field with a
  `Browse...` button, two progress bars (overall and current tensor) and `Start`,
  `Stop`, `Close` buttons.

Pressing `Pack` emits `VHWidgetGGUFPackCtl::packRequested()` →
`MainWindow::onPackRequested()` → `VHWidgetGGUFPackProcess::StartProcess()`, which
shows the process window and resets the log, progress and buttons. Compression
does **not** start automatically: it starts only after the user presses `Start`.
Before packing starts, the contents of the selected output folder are cleared.

## Output Folder Layout

All results are written under the path entered in the `Output folder` field of the
process window (`VHWidgetGGUFPackProcess::outputFolder()`):

```
<outputFolder>/
└── <tensorName>/
    ├── original/
    │   ├── <name>_part1.bf16
    │   ├── <name>_part2.bf16
    │   └── ...
    ├── compressed/
    │   ├── <name>_part1.bf16.pushk
    │   ├── <name>_part2.bf16.pushk
    │   └── ...
    └── tmp/
        └── ... (pushk2 logs and working files)
```

- Each tensor gets its own folder whose name is derived from the tensor name by
  `SafeFolderName()`: letters, digits, `_`, `-` and `.` are kept, other characters
  are replaced with `_`, and an empty result falls back to `model`.
- `original/` — uncompressed BF16 array parts (`.bf16`).
- `compressed/` — the same parts compressed by `pushk2` (`.bf16.pushk`).
- `tmp/` — log/working folder for `pushk2` (passed via `-logfolder`); it is cleared
  before every `pushk2` call.

## Packing Procedure (Step by Step)

### Step 0 — Preparation: verify `pushk2`, output folder and parameters

- At the very beginning the process checks whether the `pushk2` binary is available
  (`VHPushKCaller::isAvailable()`, searching `PATH`, `$HOME/bin/pushk2`,
  `$HOME/bin/pushk2/pushk2` and the current directory).
- If `pushk2` is not found, packing stops immediately with an error message in the
  log and status line: no parts are processed and no files are created.
- The output folder is cleared completely (old files and subfolders are removed)
  and recreated. Failure to create or clear the folder aborts the process.
- `arrsize = packCtlWidget->arraysCount()` is validated (`arrsize > 0`).

### Step 1 — Get the list of selected tensor IDs

`VHWidgetGGUFPackProcess` asks `VHWidgetGGUFPackTensors` for the indices of the
checked tensors:

```cpp
std::vector<std::size_t> tensorIds = packTensorsWidget->selectedTensorIndices();
```

- `selectedTensorIndices()` iterates over the root items of the `QTreeWidget`,
  checks the check state of column 0 (`Qt::CheckStateRole`) and returns indices of
  items with `Qt::Checked`.
- Indices are stored in the item data under `Qt::UserRole + 2`
  (`kTensorIndexRole`) and match the tensor order in `VHGGUFModel` (independent of
  the current tree sorting).
- If the list is empty, the procedure ends with a log message that no tensors are
  selected.

### Step 2 — Extract tensor data as a BF16 array

For each `tensorIdx` from step 1, the model method is called:

```cpp
std::vector<uint16_t> bf16Data = model->ReadTensorContent(tensorIdx, 0, 0);
```

- `ReadTensorContent(tensorIndex, from_layer, layers_count)` reads the raw tensor
  bytes from the GGUF file and interprets them as 16-bit values (`uint16_t`, i.e.
  BF16/F16 elements).
- `from_layer = 0`, `layers_count = 0` mean "read the whole tensor starting from
  layer 0, all remaining layers".
- An empty result (`std::vector<uint16_t>{}`) is treated as a read error; the error
  is logged and packing stops immediately.
- Before reading, the process verifies that the tensor type is `GGML_TYPE_BF16`
  and its rank is 2 (`dims.size() == 2`). Such tensors are already filtered in
  `VHWidgetGGUFPackTensors`, but the check is repeated for safety; unsuitable
  tensors are skipped with a log message.
- The number of BF16 elements is `tensor.dim_full_size()`
  (`dims[0] * dims[1]`).

### Step 3 — Split the array into parts of `arrsize` elements

The BF16 array is split into chunks of at most `arrsize` elements:

```cpp
int arrsize = packCtlWidget->arraysCount();  // 256 / 512 / 1024 / 2048
const u64 total = bf16Data.size();
u64 offset = 0;
int part = 1;
while (offset < total) {
    u64 partSize = std::min(static_cast<u64>(arrsize), total - offset);
    // ... save and compress the part (steps 4-5)
    offset += partSize;
    ++part;
}
```

- `arrsize` is a positive integer, default `512` (allowed `Part Size` values:
  `256`, `512`, `1024`, `2048`).
- Number of parts: `Parts = ceil(ArraySize / arrsize)`; the last part may be
  shorter than `arrsize` when `ArraySize` is not a multiple of `arrsize`.
- If `arrsize <= 0`, the procedure aborts with an error in the log.

### Step 4 — Save the part original into `original/`

The original (uncompressed binary dump of the BF16 part) is written into
`original/`:

```cpp
QString originalPath = originalFolder + "/" + fileName; // <name>_part<part>.bf16
```

- Each part is stored as a plain binary dump of the BF16 array (`uint16_t` values
  in a row, little-endian, no header); file size is
  `partSize * sizeof(uint16_t)` bytes.
- If writing the original fails, an error is logged and packing stops immediately
  (compression is not performed and remaining parts/tensors are not processed).

### Step 5 — Compress the part into `compressed/` with the `.bf16.pushk` extension

Right after the original part is written successfully, it is compressed through
`VHPushKCaller`:

```cpp
QString compressedPath = compressedFolder + "/" + fileName + ".pushk";
// fileName = <name>_part<part>.bf16 -> result: <name>_part<part>.bf16.pushk
m_pushkCaller.packFile(originalPath, compressedPath,
                       "-userhint-bf16array", QString(), tmpFolder);
```

- This corresponds to the command
  `pushk2 -pack -srcfile <originalPath> -dstfile <compressedPath> -userhint-bf16array -logfolder <outputFolder>/<tensorName>/tmp`.
- Before every `pushk2` call, the contents of the tensor's `tmp/` folder are cleared
  and the folder is recreated (`ResetLogFolder()` in `VHPushKCaller`).
- On success, a log line about the compressed file is written, the compressed size
  is accumulated and the progress bars are updated.
- On failure (`packFile()` returns `false`), the error text from
  `lastError()` is logged and the whole packing process stops immediately — even
  if compression of the first part (`part1`) failed, remaining parts and tensors
  are not processed.

### Step 6 — File Names

Original files (`original/`):

```
<name>_part<part>.bf16
```

Compressed files (`compressed/`):

```
<name>_part<part>.bf16.pushk
```

where:

- `<name>` — tensor name from the GGUF model (`VHGUFFTensor::name`, for example
  `blk.0.attn_norm.weight` or `token_embd.weight`);
- `<part>` — sequential part number starting at `1` (`1`, `2`, `3`, ...);
- the original extension is `.bf16`, the compressed extension is
  `.bf16.pushk`.

Example for tensor `token_embd.weight` with `ArraySize = 1536` and `arrsize = 512`:

```
<outputFolder>/token_embd.weight/original/token_embd.weight_part1.bf16
<outputFolder>/token_embd.weight/original/token_embd.weight_part2.bf16
<outputFolder>/token_embd.weight/original/token_embd.weight_part3.bf16

<outputFolder>/token_embd.weight/compressed/token_embd.weight_part1.bf16.pushk
<outputFolder>/token_embd.weight/compressed/token_embd.weight_part2.bf16.pushk
<outputFolder>/token_embd.weight/compressed/token_embd.weight_part3.bf16.pushk
```

After a tensor is packed, `VHWidgetGGUFPackTensors::setPackedInfo()` fills the
`Packed Size` column (sum of compressed part sizes) and the `Ratio %` column
(remaining percentage of the original size).

## Process Log (VHWidgetGGUFPackProcess)

All stages are mirrored in the log view (`QPlainTextEdit`, read-only):

- `Model: <display_name>` — model name at start (`StartProcess`).
- `Starting packing process ...` — start of the process.
- For each tensor:
  `Processing <name> (id=<idx>, elements=<N>, arrsize=<A>, parts=<M>) ...`
- On success: log lines reporting how many originals were saved under
  `original/` and how many parts were compressed under `compressed/`.
- On a read/write/compression error: `<name>: error — <description>` and a
  message that packing was interrupted.
- `Packing process finished. Processed <K> tensors.` — completion.

## Status Line

Above the log view, a status label (`QLabel`, `m_statusLabel`) shows which tensor
and phase is currently being processed:

- `Ready to pack` — initial state (before start / after completion).
- `Extraction: <name> (part X/Y)` — reading/writing the original part.
- `Compression: <name> (part X/Y)` — compressing the part through `pushk2`.
- `Packing finished` — process completed.
- `Error: ...` — preparation/parameter errors (including `pushk2` not found).

## Error Handling and Edge Cases

| Situation | Action |
|-----------|--------|
| Model not loaded / `nullptr` | Log: `(not loaded)`; procedure is not executed. |
| No checked tensors | Log: no tensors selected; finish without error. |
| `arrsize <= 0` | Error in the log, procedure aborted. |
| `pushk2` not found in the system | Error in log/status, **immediate stop** without processing parts and without writing files. |
| Failed to create or clear output folder / `original` / `compressed` / `tmp` | Error in the log, procedure aborted. |
| Failed to clear `tmp` before a `pushk2` call | Error in the log (`lastError()`), immediate stop. |
| Empty `ReadTensorContent` result | Error in the log, **immediate stop**. |
| Failed to write the original part | Error in the log, **immediate stop** (compression is not performed). |
| Compression failure of any part (`packFile() == false`), including `part1` | Error with `lastError()` text in the log, **immediate stop of the whole process**; remaining parts/tensors are not processed. |
| User presses `Stop` | Packing stops after the current check point (before the next tensor or part); already written files remain. |
| `ArraySize` is not a multiple of `arrsize` | The last part is shorter than `arrsize` and is written as-is. |
| Tensor is not BF16 or not 2D | The tensor is skipped with a log message. |

## Relation to the Code

- `VHWidgetGGUFPackProcess::StartProcess(VHGGUFModel *model)` — entry point; shows
  the window and prints the initial log lines.
- `VHWidgetGGUFPackTensors::selectedTensorIndices()` — step 1 (list of IDs).
- `VHGGUFModel::ReadTensorContent(std::size_t, size_t, size_t)` — step 2 (BF16
  array).
- `VHWidgetGGUFPackCtl::arraysCount()` — step 3 (part size).
- `VHWidgetGGUFPackProcess::outputFolder()` / `m_outputFolderEdit` — steps 4/5
  (output folder, selected in the process window).
- `VHPushKCaller::isAvailable()` — step 0 (check for `pushk2`).
- `VHPushKCaller::packFile()` — step 5 (compress a part into `.bf16.pushk`).
- File name templates `<name>_part<part>.bf16` (in `original/`) and
  `<name>_part<part>.bf16.pushk` (in `compressed/`) — step 6.
