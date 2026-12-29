/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_selecttensoritem/wdg_selecttensoritem.hpp
 * Content size  : 1578
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 098b4a9909ccaa055c2c8cdc4d2c36d0
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_selecttensoritem.hpp
 * @brief Элемент дерева выбора тензоров с сортировкой по колонкам.
 */

#pragma once

#include <QTreeWidgetItem>

/**
 * @brief Элемент списка выбора 2D BF16-тензоров с сортировкой по колонкам.
 * @details Числовые колонки сравниваются по значению из Qt::UserRole:
 *          № (0), Shape (2, по dims[0], затем dims[1]), ArraySize (3),
 *          Parts (4), Smartsize (5), Packed Size (6), Ratio % (7).
 *          Колонка Name (1) сравнивается без учёта регистра.
 */
class VHSelectTensorItem : public QTreeWidgetItem
{
public:
    /**
     * @brief Конструирует элемент.
     * @param parent Родительский элемент или дерево, если есть.
     */
    explicit VHSelectTensorItem(QTreeWidget *parent = nullptr);

    /**
     * @brief Сравнивает элементы для сортировки.
     * @details Колонки 0, 3, 4, 5, 6, 7 сравниваются как числа из Qt::UserRole,
     *          колонка 2 — по паре чисел из Qt::UserRole и Qt::UserRole + 1,
     *          колонка Name — без учёта регистра.
     * @param other Сравниваемый элемент.
     * @return `true`, если этот элемент меньше `other`.
     */
    bool operator<(const QTreeWidgetItem &other) const override;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_selecttensoritem/wdg_selecttensoritem.hpp
 * Revision         : 0.2.2
 * Content size     : 1578
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 098b4a9909ccaa055c2c8cdc4d2c36d0
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */