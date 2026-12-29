/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/scan/scan.hpp
 * Content size  : 681
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 08a788f9436b3fca69585ee5060b72fc
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include <string>

#include "gguf/vhgguf.hpp"
#include "mods/cli/cli.hpp"

/**
 * @brief Open and fully parse the GGUF model structure.
 * @param gguf GGUF reader instance to populate.
 * @param modelFileName Path to the model file.
 * @return `vok` on success, error code otherwise.
 */
verr Scan_GGUF_File(VHGGUF & gguf, const std::string &modelFileName);

/**
 * @brief Open and fully parse the GGUF model structure from CLI arguments.
 * @param gguf GGUF reader instance to populate.
 * @param args Parsed CLI arguments (provides the model file path).
 * @return `vok` on success, error code otherwise.
 */
verr Scan_GGUF_File(VHGGUF & gguf, const CLIArgs &args);
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/scan/scan.hpp
 * Revision         : 0.2.2
 * Content size     : 681
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 08a788f9436b3fca69585ee5060b72fc
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */