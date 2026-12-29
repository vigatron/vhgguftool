/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_vlinesep/vlinesep.cpp
 * Content size  : 457
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 014e18da27ae1964b84cdba08821b71d
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file vlinesep.cpp
 * @brief Реализация вертикального визуального разделителя.
 */

#include "vlinesep.hpp"

/**
 * @brief Конструирует разделитель.
 * @param parent Родительский виджет, если есть.
 */
VLineSep::VLineSep(QWidget *parent)
    : QFrame(parent)
{
    setMinimumWidth(4);
    setFrameShape(QFrame::VLine);
    setFrameShadow(QFrame::Sunken);
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_vlinesep/vlinesep.cpp
 * Revision         : 0.2.2
 * Content size     : 457
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 014e18da27ae1964b84cdba08821b71d
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */