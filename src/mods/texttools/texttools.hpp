/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/texttools/texttools.hpp
 * Content size  : 653
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : a5909c6587b4f84143491a7f0204b436
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include <string>
#include <cstdint>

/** @brief Convert a value to hexadecimal string. @param val Value. @return Hex string. */
std::string addrhex(uint64_t val);
/** @brief Dump a BF16 value. @param v Value. */
void dump_bf16(uint16_t v);
/**
 * @brief Format a size in bytes as a compact "smart" string.
 * @details Uses binary units (1024-based). Values below 1 KiB are printed as
 *          plain bytes; larger values use K/M/G/T with the remainder truncated.
 *          Examples: 368 -> "368", 1024 -> "1K", 1048600 -> "1M".
 * @param val Size in bytes.
 * @return Human-readable size string.
 */
std::string smartsize(size_t val);
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/texttools/texttools.hpp
 * Revision         : 0.2.2
 * Content size     : 653
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : a5909c6587b4f84143491a7f0204b436
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */