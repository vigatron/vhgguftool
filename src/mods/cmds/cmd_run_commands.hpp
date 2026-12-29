/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/cmds/cmd_run_commands.hpp
 * Content size  : 218
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : c8793b9ff269f1e4b94426222f47091a
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include "gguf/vhgguf.hpp"
#include "mods/cli/cli.hpp"

/** @brief Execute application logic. @param args Parsed CLI arguments. @return Result code. */
verr RunCommand(VHGGUF & gguf, const CLIArgs &args);
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/cmds/cmd_run_commands.hpp
 * Revision         : 0.2.2
 * Content size     : 218
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : c8793b9ff269f1e4b94426222f47091a
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */