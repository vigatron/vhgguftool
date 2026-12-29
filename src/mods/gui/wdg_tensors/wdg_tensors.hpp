/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_tensors/wdg_tensors.hpp
 * Content size  : 1864
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : f9f42644ccd0b7cee3273215764570ba
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_tensors.hpp
 * @brief Виджет отображения списка тензоров модели gguf в виде дерева.
 */

#pragma once

#include <QWidget>

class QGroupBox;
class QTreeWidget;
class QVBoxLayout;
class VHGGUFModel;

/**
 * @brief Виджет отображения списка тензоров модели gguf.
 * @details Главный элемент — QGroupBox с заголовком "Tensors List",
 *          внутри которого находится QTreeWidget со списком tensor-записей.
 *          Колонки: Name, Shape, Type, TensorOffset, FileOffset, BlockSize.
 */
class VHWidgetGGUFTensors : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Конструирует виджет.
     * @param parent Родительский виджет, если есть.
     */
    explicit VHWidgetGGUFTensors(QWidget *parent = nullptr);

    /**
     * @brief Деструктор.
     */
    ~VHWidgetGGUFTensors() override = default;

    /**
     * @brief Загружает список тензоров из модели.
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
    QGroupBox * m_box = nullptr;
    QTreeWidget * m_tree = nullptr;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_tensors/wdg_tensors.hpp
 * Revision         : 0.2.2
 * Content size     : 1864
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : f9f42644ccd0b7cee3273215764570ba
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */