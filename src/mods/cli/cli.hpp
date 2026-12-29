/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/cli/cli.hpp
 * Content size  : 270
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 547a960932d00a779181e42de7351aae
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include "aiplatform.hpp"
#include "cliparams.hpp"

/** @brief Parse command line arguments. @param args Output arguments. @param argc Argument count. @param argv Argument values. @return Result code. */
verr ParseCLI(CLIArgs &args, int argc, char **argv);
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/cli/cli.hpp
 * Revision         : 0.2.2
 * Content size     : 270
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 547a960932d00a779181e42de7351aae
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */