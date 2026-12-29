/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_pack_tensors/wdg_pack_tensors.cpp
 * Content size  : 12585
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 0e0628222ba79245e2190e9dd4cb8494
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_pack_tensors.cpp
 * @brief Реализация виджета выбора и упаковки 2D BF16-тензоров модели gguf.
 */

#include "wdg_pack_tensors.hpp"

#include "gguf/ggml_type.hpp"
#include "gguf/vhggufmodel/vhggufmodel.hpp"
#include "gguf/vhgguftensor.hpp"
#include "texttools/texttools.hpp"
#include "wdg_selecttensoritem/wdg_selecttensoritem.hpp"

#include <QGroupBox>
#include <QHeaderView>
#include <QTreeWidget>
#include <QVariant>
#include <QVBoxLayout>

#include <exception>

namespace {

// Роль данных колонки 0 для индекса тензора в VHGGUFModel.
constexpr int kTensorIndexRole = Qt::UserRole + 2;

/**
 * @brief Формирует текст размерности тензора в виде "4096 × 11008".
 * @param tensor Дескриптор тензора (dims.size() == 2).
 * @return Строка размерности.
 */
QString ShapeText(const VHGUFFTensor &tensor)
{
    return QStringLiteral("%1 × %2")
        .arg(QString::number(tensor.dims[0]), QString::number(tensor.dims[1]));
}

/**
 * @brief Вычисляет число элементов тензора без выброса исключения.
 * @param tensor Дескриптор тензора.
 * @return Число элементов или 0 при переполнении.
 */
u64 SafeElements(const VHGUFFTensor &tensor)
{
    try {
        return tensor.dim_full_size();
    } catch (const std::exception &) {
        return 0;
    }
}

/**
 * @brief Вычисляет размер тензора в байтах без выброса исключения.
 * @param tensor Дескриптор тензора.
 * @return Размер в байтах или 0 при ошибке.
 */
u64 SafeBytes(const VHGUFFTensor &tensor)
{
    try {
        return tensor.block_size_full();
    } catch (const std::exception &) {
        return 0;
    }
}

/**
 * @brief Заполняет элемент дерева данными тензора.
 * @param item Элемент дерева.
 * @param tensor Дескриптор тензора.
 * @param tensorIndex Индекс тензора в VHGGUFModel.
 * @param number Порядковый номер отображаемого тензора (с 1).
 * @param arraysCount Значение QSpinBox ArraysCount для расчёта Parts.
 */
void FillItem(VHSelectTensorItem *item, const VHGUFFTensor &tensor,
              std::size_t tensorIndex, int number, int arraysCount)
{
    const u64 elements = SafeElements(tensor);
    const u64 bytes = SafeBytes(tensor);
    const u64 parts = arraysCount > 0
                          ? elements / static_cast<u64>(arraysCount)
                          : 0;

    item->setText(0, QStringLiteral("#%1").arg(number));
    item->setCheckState(0, Qt::Unchecked);
    item->setData(0, Qt::UserRole,
                  QVariant::fromValue<qulonglong>(static_cast<qulonglong>(number)));
    item->setData(0, kTensorIndexRole,
                  QVariant::fromValue<qulonglong>(
                      static_cast<qulonglong>(tensorIndex)));

    item->setText(1, QString::fromStdString(tensor.name));

    item->setText(2, ShapeText(tensor));
    item->setData(2, Qt::UserRole,
                  QVariant::fromValue<qulonglong>(tensor.dims[0]));
    item->setData(2, Qt::UserRole + 1,
                  QVariant::fromValue<qulonglong>(tensor.dims[1]));

    item->setText(3, QString::number(elements));
    item->setData(3, Qt::UserRole,
                  QVariant::fromValue<qulonglong>(elements));

    item->setText(4, QString::number(parts));
    item->setData(4, Qt::UserRole,
                  QVariant::fromValue<qulonglong>(parts));

    item->setText(5, QString::fromStdString(
                         smartsize(static_cast<size_t>(bytes))));
    item->setData(5, Qt::UserRole,
                  QVariant::fromValue<qulonglong>(bytes));
}

} // namespace

/**
 * @brief Конструирует виджет.
 * @details Создаёт QTreeWidget с колонками #, Name, Shape, ArraySize,
 *          Parts, Smartsize, Packed Size, Ratio % внутри QGroupBox "Pack Tensors".
 *          Создание элементов выполняется в CreateObjects(),
 *          формирование layout — в CreateLayout().
 * @param parent Родительский виджет, если есть.
 */
VHWidgetGGUFPackTensors::VHWidgetGGUFPackTensors(QWidget *parent)
    : QWidget(parent)
{
    CreateObjects();
    CreateLayout();
}

/**
 * @brief Создаёт UI/GUI элементы виджета.
 * @details Все элементы создаются через `new` и сохраняются в членах класса.
 */
void VHWidgetGGUFPackTensors::CreateObjects()
{
    m_layout = new QVBoxLayout(this);

    // Главный элемент — групповая рамка со списком тензоров.
    m_box = new QGroupBox(QStringLiteral("Pack Tensors"), this);
    m_boxLayout = new QVBoxLayout(m_box);

    m_tree = new QTreeWidget(m_box);
    m_tree->setColumnCount(8);
    m_tree->setHeaderLabels({
        QStringLiteral("#"),
        QStringLiteral("Name"),
        QStringLiteral("Shape"),
        QStringLiteral("ArraySize"),
        QStringLiteral("Parts"),
        QStringLiteral("Smartsize"),
        QStringLiteral("Packed Size"),
        QStringLiteral("Ratio %")});

    // Разрешаем пользователю свободно менять ширину колонок.
    m_tree->header()->setSectionResizeMode(QHeaderView::Interactive);
    // Первая колонка ("#") сделана достаточно широкой, чтобы номер
    // отображался полностью, без усечения "...".
    m_tree->setColumnWidth(0, 90);  // #
    m_tree->setColumnWidth(1, 180); // Name
    m_tree->setColumnWidth(2, 120); // Shape
    m_tree->setColumnWidth(3, 110); // ArraySize
    m_tree->setColumnWidth(4, 90);  // Parts
    m_tree->setColumnWidth(5, 90);  // Smartsize
    m_tree->setColumnWidth(6, 100); // Packed Size
    m_tree->setColumnWidth(7, 80);  // Ratio %

    // Сортировка по колонкам (клик по заголовку); стартовый порядок — по №.
    m_tree->setSortingEnabled(true);
    m_tree->sortByColumn(0, Qt::AscendingOrder);
}

/**
 * @brief Формирует layout виджета из созданных компонентов.
 */
void VHWidgetGGUFPackTensors::CreateLayout()
{
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_boxLayout->setContentsMargins(6, 6, 6, 6);
    m_boxLayout->addWidget(m_tree);
    m_layout->addWidget(m_box);
}

/**
 * @brief Загружает список 2D BF16-тензоров из модели.
 * @details В дерево добавляются только тензоры типа BF16 размерности 2;
 *          остальные пропускаются. При `model == nullptr` дерево очищается.
 * @param model Указатель на модель gguf (может быть пустым).
 */
void VHWidgetGGUFPackTensors::setModel(const VHGGUFModel * model)
{
    // Запоминаем текущую сортировку, чтобы восстановить её после наполнения.
    const int sortColumn = m_tree->header()->sortIndicatorSection();
    const Qt::SortOrder sortOrder = m_tree->header()->sortIndicatorOrder();

    // На время наполнения отключаем сортировку (иначе O(n^2) на больших моделях).
    m_tree->setSortingEnabled(false);
    m_tree->clear();

    if (model) {
        const u64 count = model->get_tensor_count();
        int number = 0;

        for (u64 i = 0; i < count; ++i) {
            const std::size_t tensorIndex = static_cast<std::size_t>(i);
            const VHGUFFTensor &tensor = model->GetTensor(tensorIndex);

            if (tensor.type != GGML_TYPE_BF16 || tensor.dims.size() != 2)
                continue;

            ++number;
            auto *item = new VHSelectTensorItem(m_tree);
            FillItem(item, tensor, tensorIndex, number, m_arraysCount);
        }
    }

    m_tree->setSortingEnabled(true);
    m_tree->sortByColumn(sortColumn, sortOrder);
}

/**
 * @brief Возвращает индексы отмеченных тензоров в модели.
 * @details Индексы соответствуют порядку тензоров в VHGGUFModel и
 *          не зависят от текущей сортировки дерева. Возвращаются
 *          только строки с установленным флажком.
 * @return Список индексов выбранных тензоров.
 */
std::vector<std::size_t> VHWidgetGGUFPackTensors::selectedTensorIndices() const
{
    std::vector<std::size_t> result;
    for (int i = 0; i < m_tree->topLevelItemCount(); ++i) {
        const QTreeWidgetItem *item = m_tree->topLevelItem(i);
        if (item->checkState(0) != Qt::Checked)
            continue;

        result.push_back(static_cast<std::size_t>(
            item->data(0, kTensorIndexRole).toULongLong()));
    }
    return result;
}

/**
 * @brief Устанавливает значение ArraysCount для расчёта колонки Parts.
 * @details Пересчитывает Parts = ArraySize / count для всех элементов
 *          дерева и сохраняет значение для последующего заполнения.
 * @param count Значение QSpinBox ArraysCount (должно быть больше 0).
 */
void VHWidgetGGUFPackTensors::setArraysCount(int count)
{
    if (count <= 0 || count == m_arraysCount)
        return;

    m_arraysCount = count;
    UpdatePartsColumn();
}

/**
 * @brief Пересчитывает значения колонки Parts для всех элементов дерева.
 */
void VHWidgetGGUFPackTensors::UpdatePartsColumn()
{
    // Запоминаем текущую сортировку, чтобы восстановить её после пересчёта.
    const int sortColumn = m_tree->header()->sortIndicatorSection();
    const Qt::SortOrder sortOrder = m_tree->header()->sortIndicatorOrder();

    m_tree->setSortingEnabled(false);
    for (int i = 0; i < m_tree->topLevelItemCount(); ++i) {
        QTreeWidgetItem *item = m_tree->topLevelItem(i);
        const u64 elements = item->data(3, Qt::UserRole).toULongLong();
        const u64 parts = m_arraysCount > 0
                              ? elements / static_cast<u64>(m_arraysCount)
                              : 0;
        item->setText(4, QString::number(parts));
        item->setData(4, Qt::UserRole,
                      QVariant::fromValue<qulonglong>(parts));
    }
    m_tree->setSortingEnabled(true);
    m_tree->sortByColumn(sortColumn, sortOrder);
}

void VHWidgetGGUFPackTensors::setPackedInfo(std::size_t tensorIndex,
                                            qint64 packedSize,
                                            qint64 originalSize)
{
    // Ищем строку дерева по индексу тензора (независимо от сортировки).
    for (int i = 0; i < m_tree->topLevelItemCount(); ++i) {
        QTreeWidgetItem *item = m_tree->topLevelItem(i);
        const std::size_t idx = static_cast<std::size_t>(
            item->data(0, kTensorIndexRole).toULongLong());
        if (idx != tensorIndex)
            continue;

        // Колонка 6 — Packed Size (байт, форматировано через smartsize).
        item->setText(6, QString::fromStdString(
                             smartsize(static_cast<size_t>(packedSize))));
        item->setData(6, Qt::UserRole,
                      QVariant::fromValue<qulonglong>(packedSize));

        // Колонка 7 — Ratio % = packedSize / originalSize * 100
        // (сколько процентов осталось от оригинального размера),
        // отображается с двумя знаками после запятой.
        double ratio = 0.0;
        if (originalSize > 0)
            ratio = (packedSize * 100.0) / static_cast<double>(originalSize);
        item->setText(7, QStringLiteral("%1%").arg(ratio, 0, 'f', 2));
        item->setData(7, Qt::UserRole,
                      QVariant::fromValue<qulonglong>(
                          static_cast<qulonglong>(ratio)));

        break;
    }
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_pack_tensors/wdg_pack_tensors.cpp
 * Revision         : 0.2.2
 * Content size     : 12585
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 0e0628222ba79245e2190e9dd4cb8494
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */