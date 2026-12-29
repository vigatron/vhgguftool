/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/cmds/cmd_show_signs_map.hpp
 * Content size  : 298
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : c5303f4902d542dfc56050faaa8c5962
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include "gguf/vhgguf.hpp"

/** @brief Show sign maps for a range of widths. @param arrsigns Sign bits. @param width_min Minimum width. @param width_max Maximum width. @return vok. */
verr cmdShowSignsMap(const std::vector<uint8_t> & arrsigns, uint16_t width_min, uint16_t width_max);
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/cmds/cmd_show_signs_map.hpp
 * Revision         : 0.2.2
 * Content size     : 298
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : c5303f4902d542dfc56050faaa8c5962
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */