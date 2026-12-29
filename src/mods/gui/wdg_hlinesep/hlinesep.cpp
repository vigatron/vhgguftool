/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_hlinesep/hlinesep.cpp
 * Content size  : 462
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 79f770b66779dd672282b3f419b2dd36
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file hlinesep.cpp
 * @brief Реализация горизонтального визуального разделителя.
 */

#include "hlinesep.hpp"

/**
 * @brief Конструирует разделитель.
 * @param parent Родительский виджет, если есть.
 */
HLineSep::HLineSep(QWidget *parent)
    : QFrame(parent)
{
    setMinimumHeight(4);
    setFrameShape(QFrame::HLine);
    setFrameShadow(QFrame::Sunken);
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_hlinesep/hlinesep.cpp
 * Revision         : 0.2.2
 * Content size     : 462
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 79f770b66779dd672282b3f419b2dd36
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */