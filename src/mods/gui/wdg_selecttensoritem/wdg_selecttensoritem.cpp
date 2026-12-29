/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_selecttensoritem/wdg_selecttensoritem.cpp
 * Content size  : 1901
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 6925561db88ef861ea0d46650b03a6f6
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_selecttensoritem.cpp
 * @brief Реализация элемента дерева выбора тензоров с сортировкой.
 */

#include "wdg_selecttensoritem.hpp"

#include <QTreeWidget>

/**
 * @brief Конструирует элемент.
 * @param parent Родительский элемент или дерево, если есть.
 */
VHSelectTensorItem::VHSelectTensorItem(QTreeWidget *parent)
    : QTreeWidgetItem(parent)
{
}

/**
 * @brief Сравнивает элементы для сортировки.
 * @details Колонки 0, 3, 4, 5, 6, 7 сравниваются как числа из Qt::UserRole,
 *          колонка 2 — по паре чисел из Qt::UserRole и Qt::UserRole + 1,
 *          колонка Name — без учёта регистра.
 * @param other Сравниваемый элемент.
 * @return `true`, если этот элемент меньше `other`.
 */
bool VHSelectTensorItem::operator<(const QTreeWidgetItem &other) const
{
    const QTreeWidget *tree = treeWidget();
    const int column = tree ? tree->sortColumn() : 0;

    if (column == 2) {
        const qulonglong a0 = data(2, Qt::UserRole).toULongLong();
        const qulonglong b0 = other.data(2, Qt::UserRole).toULongLong();
        if (a0 != b0)
            return a0 < b0;

        const qulonglong a1 = data(2, Qt::UserRole + 1).toULongLong();
        const qulonglong b1 = other.data(2, Qt::UserRole + 1).toULongLong();
        return a1 < b1;
    }

    if (column == 0 || column == 3 || column == 4 || column == 5 ||
        column == 6 || column == 7) {
        const qulonglong a = data(column, Qt::UserRole).toULongLong();
        const qulonglong b = other.data(column, Qt::UserRole).toULongLong();
        return a < b;
    }

    return QString::compare(text(column), other.text(column), Qt::CaseInsensitive) < 0;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_selecttensoritem/wdg_selecttensoritem.cpp
 * Revision         : 0.2.2
 * Content size     : 1901
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 6925561db88ef861ea0d46650b03a6f6
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */