/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_tensoritem/wdg_tensoritem.hpp
 * Content size  : 1654
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : d51ac8e097b0d60b5eed3c69105636de
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_tensoritem.hpp
 * @brief Элемент дерева тензоров с корректной сортировкой по колонкам.
 */

#pragma once

#include <QTreeWidgetItem>

/**
 * @brief Элемент списка тензоров с числовой сортировкой.
 * @details По умолчанию QTreeWidgetItem сравнивает текст (Qt::DisplayRole),
 *          из-за чего колонки Type/BlockSize сортируются лексикографически
 *          ("10" < "5"). Этот класс сравнивает числовые колонки по значению
 *          из Qt::UserRole, а колонку Name — без учёта регистра.
 *          Числовые колонки: Type(2), TensorOffset(3), FileOffset(4),
 *          BlockSize(5).
 */
class VHTensorItem : public QTreeWidgetItem
{
public:
    /**
     * @brief Конструирует элемент.
     * @param parent Родительский элемент или дерево, если есть.
     */
    explicit VHTensorItem(QTreeWidget *parent = nullptr);

    /**
     * @brief Сравнивает элементы для сортировки.
     * @details Числовые колонки сравниваются как u64 из Qt::UserRole,
     *          Name — без учёта регистра, остальные — как текст.
     * @param other Сравниваемый элемент.
     * @return `true`, если этот элемент меньше `other`.
     */
    bool operator<(const QTreeWidgetItem &other) const override;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_tensoritem/wdg_tensoritem.hpp
 * Revision         : 0.2.2
 * Content size     : 1654
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : d51ac8e097b0d60b5eed3c69105636de
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */