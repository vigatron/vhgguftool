/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_metadata/wdg_metadata.hpp
 * Content size  : 1583
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : dd3f614906bbb1f4a1ecc5ce4875b786
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_metadata.hpp
 * @brief Виджет отображения Meta Info модели gguf в виде дерева.
 */

#pragma once

#include <QWidget>

class QTreeWidget;
class QVBoxLayout;
class VHGGUFModel;

/**
 * @brief Виджет отображения Meta Info модели gguf.
 * @details Содержит QTreeWidget для отображения списка metadata-записей.
 */
class VHWidgetGGUFMetadata : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Конструирует виджет.
     * @param parent Родительский виджет, если есть.
     */
    explicit VHWidgetGGUFMetadata(QWidget *parent = nullptr);

    /**
     * @brief Деструктор.
     */
    ~VHWidgetGGUFMetadata() override = default;

    /**
     * @brief Загружает список metadata из модели.
     * @details При `model == nullptr` дерево очищается.
     * @param model Указатель на модель gguf (может быть пустым).
     */
    void setModel(const VHGGUFModel * model);

private:
    /**
     * @brief Создаёт UI/GUI элементы виджета.
     * @details Все элементы создаются через `new` и сохраняются в членах класса.
     */
    void CreateObjects();

    /**
     * @brief Формирует layout виджета из созданных компонентов.
     */
    void CreateLayout();

    QVBoxLayout * m_layout = nullptr;
    QTreeWidget * m_tree = nullptr;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_metadata/wdg_metadata.hpp
 * Revision         : 0.2.2
 * Content size     : 1583
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : dd3f614906bbb1f4a1ecc5ce4875b786
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */