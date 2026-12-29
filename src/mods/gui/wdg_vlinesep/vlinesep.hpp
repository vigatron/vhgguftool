/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_vlinesep/vlinesep.hpp
 * Content size  : 854
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : defe032c0680ebbf4aec33b81f20d111
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file vlinesep.hpp
 * @brief Вертикальный визуальный разделитель для горизонтальных layout'ов.
 */

#pragma once

#include <QFrame>

/**
 * @brief Вертикальный визуальный разделитель.
 * @details «Вдавленная» (Sunken) вертикальная линия минимальной ширины 4 px.
 *          Используется для разделения полей в горизонтальных контейнерах
 *          (например, в строке состояния).
 */
class VLineSep : public QFrame
{
public:
    /**
     * @brief Конструирует разделитель.
     * @param parent Родительский виджет, если есть.
     */
    explicit VLineSep(QWidget *parent = nullptr);
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_vlinesep/vlinesep.hpp
 * Revision         : 0.2.2
 * Content size     : 854
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : defe032c0680ebbf4aec33b81f20d111
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */