/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/misc/visual.hpp
 * Content size  : 485
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 3e63a7b95dcdbfd569e8a6d6dd960af5
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include "vhgguf.hpp"

/** @brief Print a 2D bit field.
 *  @param arr Bit array.
 *  @param w Width. */
void ShowBitField2D(const std::vector<uint8_t> &arr, size_t w, bool boolean=false);

/** @brief Extract sign bits of a tensor.
 * @param gguf GGUF reader.
 * @param tensorname Tensor name.
 * @param layer Layer index. @return Sign bit array.
 * */
std::vector<uint8_t> ExtractTensorsSigns(
    VHGGUF &gguf,
    const std::string &tensorname,
    std::size_t layer);
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/misc/visual.hpp
 * Revision         : 0.2.2
 * Content size     : 485
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 3e63a7b95dcdbfd569e8a6d6dd960af5
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */