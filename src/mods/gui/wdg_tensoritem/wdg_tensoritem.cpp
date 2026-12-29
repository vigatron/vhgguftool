/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_tensoritem/wdg_tensoritem.cpp
 * Content size  : 1575
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : fd840cbc299080571a7b9ac202aad0fb
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_tensoritem.cpp
 * @brief Реализация элемента дерева тензоров с числовой сортировкой.
 */

#include "wdg_tensoritem.hpp"

#include <QTreeWidget>

/**
 * @brief Конструирует элемент.
 * @param parent Родительский элемент или дерево, если есть.
 */
VHTensorItem::VHTensorItem(QTreeWidget *parent)
    : QTreeWidgetItem(parent)
{
}

/**
 * @brief Сравнивает элементы для сортировки.
 * @details Числовые колонки (Type, TensorOffset, FileOffset, BlockSize)
 *          сравниваются как u64 из Qt::UserRole, Name — без учёта регистра,
 *          остальные колонки — как текст.
 * @param other Сравниваемый элемент.
 * @return `true`, если этот элемент меньше `other`.
 */
bool VHTensorItem::operator<(const QTreeWidgetItem &other) const
{
    const QTreeWidget *tree = treeWidget();
    const int column = tree ? tree->sortColumn() : 0;

    // Числовые колонки: Type(2), TensorOffset(3), FileOffset(4), BlockSize(5).
    if (column >= 2) {
        const qulonglong a = data(column, Qt::UserRole).toULongLong();
        const qulonglong b = other.data(column, Qt::UserRole).toULongLong();
        return a < b;
    }

    // Name(0) — без учёта регистра; Shape(1) — как текст.
    return QString::compare(text(column), other.text(column), Qt::CaseInsensitive) < 0;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_tensoritem/wdg_tensoritem.cpp
 * Revision         : 0.2.2
 * Content size     : 1575
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : fd840cbc299080571a7b9ac202aad0fb
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */