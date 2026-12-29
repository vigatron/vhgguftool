/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/cmds/cmd_show_signs_map.cpp
 * Content size  : 475
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 61c40e07c789ba1193cd567dc89b6c04
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "cmd_show_signs_map.hpp"
#include "mods/misc/visual.hpp"


/**
 * @brief Show sign maps for a range of widths.
 * @param arrsigns Sign bits.
 * @param width_min Minimum width.
 * @param width_max Maximum width. @return vok. */
verr cmdShowSignsMap(const std::vector<uint8_t> & arrsigns, uint16_t width_min, uint16_t width_max) {

    printf("\n");
    for (size_t w = width_min; w <= width_max; w++)
    {
        ShowBitField2D(arrsigns, w);
    }
    return vok;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/cmds/cmd_show_signs_map.cpp
 * Revision         : 0.2.2
 * Content size     : 475
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 61c40e07c789ba1193cd567dc89b6c04
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */