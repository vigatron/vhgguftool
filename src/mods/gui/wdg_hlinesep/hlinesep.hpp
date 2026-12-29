/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_hlinesep/hlinesep.hpp
 * Content size  : 799
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : a1ce3d9505f791ca8f7199e907026848
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file hlinesep.hpp
 * @brief Горизонтальный визуальный разделитель для вертикальных layout'ов.
 */

#pragma once

#include <QFrame>

/**
 * @brief Горизонтальный визуальный разделитель.
 * @details «Вдавленная» (Sunken) горизонтальная линия минимальной высоты 4 px.
 *          Используется для разделения элементов в вертикальных контейнерах.
 */
class HLineSep : public QFrame
{
public:
    /**
     * @brief Конструирует разделитель.
     * @param parent Родительский виджет, если есть.
     */
    explicit HLineSep(QWidget *parent = nullptr);
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_hlinesep/hlinesep.hpp
 * Revision         : 0.2.2
 * Content size     : 799
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : a1ce3d9505f791ca8f7199e907026848
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */