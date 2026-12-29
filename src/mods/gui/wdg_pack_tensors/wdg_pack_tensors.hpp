/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_pack_tensors/wdg_pack_tensors.hpp
 * Content size  : 4709
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 9ebf7bee8dad178ea733921c5c4f41e8
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_pack_tensors.hpp
 * @brief Виджет выбора и упаковки 2D BF16-тензоров модели gguf.
 */

#pragma once

#include <QWidget>

#include <cstddef>
#include <vector>

class QGroupBox;
class QTreeWidget;
class QVBoxLayout;
class VHGGUFModel;

/**
 * @brief Виджет выбора и упаковки 2D BF16-тензоров модели gguf.
 * @details Главный элемент — QGroupBox с заголовком "Pack Tensors",
 *          внутри которого находится QTreeWidget со списком тензоров BF16 размерности 2.
 *          Колонки: № (чекбокс и номер), Name, Shape, ArraySize, Parts, Smartsize,
 *          Packed Size, Ratio %.
 *          Parts = ArraySize / ArraysCount (значение QSpinBox из управления упаковкой).
 *          Колонки Packed Size и Ratio % заполняются позже, после компрессии слоя.
 *          Прогресс-бары упаковки размещены в окне процесса VHWidgetGGUFPackProcess.
 *          Одномерные тензоры и тензоры других типов не отображаются.
 */
class VHWidgetGGUFPackTensors : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Конструирует виджет.
     * @param parent Родительский виджет, если есть.
     */
    explicit VHWidgetGGUFPackTensors(QWidget *parent = nullptr);

    /**
     * @brief Деструктор.
     */
    ~VHWidgetGGUFPackTensors() override = default;

    /**
     * @brief Загружает список 2D BF16-тензоров из модели.
     * @details При `model == nullptr` дерево очищается.
     * @param model Указатель на модель gguf (может быть пустым).
     */
    void setModel(const VHGGUFModel * model);

    /**
     * @brief Устанавливает значение ArraysCount для расчёта колонки Parts.
     * @details Пересчитывает Parts = ArraySize / count для всех элементов
     *          дерева и сохраняет значение для последующего заполнения.
     * @param count Значение QSpinBox ArraysCount (должно быть больше 0).
     */
    void setArraysCount(int count);

    /**
     * @brief Возвращает индексы отмеченных тензоров в модели.
     * @details Индексы соответствуют порядку тензоров в VHGGUFModel и
     *          не зависят от текущей сортировки дерева. Возвращаются
     *          только строки с установленным флажком.
     * @return Список индексов выбранных тензоров.
     */
    std::vector<std::size_t> selectedTensorIndices() const;

    /**
     * @brief Заполняет колонки Packed Size и Ratio % для тензора.
     * @details Ищет строку дерева по индексу тензора (роль
     *          kTensorIndexRole) и записывает в колонку 6 (Packed Size)
     *          суммарный размер сжатых файлов-частей, а в колонку 7
     *          (Ratio %) — процент оставшегося от оригинального размера.
     * @param tensorIndex Индекс тензора в VHGGUFModel.
     * @param packedSize Суммарный размер сжатых файлов-частей (байт).
     * @param originalSize Размер оригинального тензора (байт).
     */
    void setPackedInfo(std::size_t tensorIndex, qint64 packedSize,
                       qint64 originalSize);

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

    /**
     * @brief Пересчитывает значения колонки Parts для всех элементов дерева.
     */
    void UpdatePartsColumn();

    QVBoxLayout * m_layout = nullptr;
    QGroupBox * m_box = nullptr;
    QVBoxLayout * m_boxLayout = nullptr;
    QTreeWidget * m_tree = nullptr;
    int m_arraysCount = 512;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_pack_tensors/wdg_pack_tensors.hpp
 * Revision         : 0.2.2
 * Content size     : 4709
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 9ebf7bee8dad178ea733921c5c4f41e8
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */