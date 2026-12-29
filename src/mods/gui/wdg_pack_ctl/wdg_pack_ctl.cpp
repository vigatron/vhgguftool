/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_pack_ctl/wdg_pack_ctl.cpp
 * Content size  : 6964
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : a5d15306ee1597984a018a3321bff885
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_pack_ctl.cpp
 * @brief Реализация виджета управления упаковкой 2D BF16-тензоров модели gguf.
 */

#include "wdg_pack_ctl.hpp"

#include "iconsdb/vhiconsdb.hpp"

#include <QFileDialog>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSize>
#include <QSpinBox>
#include <QVBoxLayout>

#include <cstdlib>

/**
 * @brief Конструирует виджет.
 * @details Создаёт QGroupBox "Pack Control" с layout, разделённым на
 *          левую (пустую) и правую (50% / 50%) части. Все элементы управления
 *          (Part Size, QSpinBox, кнопки «Pack» и «Test») размещены в правой части.
 *          Создание элементов выполняется в CreateObjects(),
 *          формирование layout — в CreateLayout().
 * @param parent Родительский виджет, если есть.
 */
VHWidgetGGUFPackCtl::VHWidgetGGUFPackCtl(QWidget *parent)
    : QWidget(parent)
{
    CreateObjects();
    CreateLayout();
}

/**
 * @brief Создаёт UI/GUI элементы виджета.
 * @details Все элементы создаются через `new` и сохраняются в членах класса.
 */
void VHWidgetGGUFPackCtl::CreateObjects()
{
    m_layout = new QVBoxLayout(this);

    // Главный элемент — групповая рамка с управлением упаковкой.
    m_box = new QGroupBox(QStringLiteral("Pack Control"), this);
    m_boxLayout = new QVBoxLayout(m_box);
    m_splitLayout = new QHBoxLayout();

    // Левая панель — оставлена пустой (резерв под будущие элементы).
    m_leftPanel = new QWidget(m_box);
    m_leftPanelLayout = new QVBoxLayout(m_leftPanel);
    m_leftPanelLayout->setContentsMargins(0, 0, 0, 0);

    // Правая панель — все элементы управления упаковкой (горизонтально в строку).
    m_rightPanel = new QWidget(m_box);
    m_rightPanelLayout = new QHBoxLayout(m_rightPanel);
    m_rightPanelLayout->setContentsMargins(0, 0, 0, 0);

    // Размер части (Part Size) — разбивка вектора на блоки по X элементам.
    m_blockSizeLabel = new QLabel(QStringLiteral("Part Size:"), m_box);
    m_blockSizeLabel->setToolTip(
        QStringLiteral("Vector split block size along X (elements)"));

    m_blockSizeSpin = new QSpinBox(m_box);
    m_blockSizeSpin->setRange(256, 2048);
    m_blockSizeSpin->setSingleStep(1);
    m_blockSizeSpin->setValue(512);
    m_blockSizeSpin->setKeyboardTracking(false);
    m_blockSizeSpin->setToolTip(
        QStringLiteral("Vector split block size along X (elements)"));
    connect(m_blockSizeSpin, qOverload<int>(&QSpinBox::valueChanged),
            this, &VHWidgetGGUFPackCtl::OnBlockSizeChanged);

    // Кнопка «Pack» (иконка layers из VHIconsDB).
    m_packButton = new QPushButton(QStringLiteral("Pack"), m_box);
    m_packButton->setIcon(VHIconsDB::GetIcon("layers"));
    m_packButton->setIconSize(QSize(16, 16));
    connect(m_packButton, &QPushButton::clicked,
            this, &VHWidgetGGUFPackCtl::packRequested);

    // Кнопка «Test» (иконка type из VHIconsDB).
    m_testButton = new QPushButton(QStringLiteral("Test"), m_box);
    m_testButton->setIcon(VHIconsDB::GetIcon("type"));
    m_testButton->setIconSize(QSize(16, 16));
}

/**
 * @brief Формирует layout виджета из созданных компонентов.
 */
void VHWidgetGGUFPackCtl::CreateLayout()
{
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_boxLayout->setContentsMargins(6, 6, 6, 6);

    // Левая и правая части — 50% / 50%.
    m_splitLayout->addWidget(m_leftPanel, 1);
    m_splitLayout->addWidget(m_rightPanel, 1);
    m_boxLayout->addLayout(m_splitLayout);

    // Все элементы управления размещаются в правой части.
    m_rightPanelLayout->addWidget(m_blockSizeLabel);
    m_rightPanelLayout->addWidget(m_blockSizeSpin, 1);
    m_rightPanelLayout->addWidget(m_packButton);
    m_rightPanelLayout->addWidget(m_testButton);

    m_layout->addWidget(m_box);
}

/**
 * @brief Приводит значение QSpinBox к допустимому набору размеров блока X.
 * @details Допустимые значения: 256, 512, 1024, 2048. Шаг на 1
 *          (стрелки, колесо, кнопки) переводит к соседнему допустимому
 *          значению в направлении шага; произвольный ввод — к ближайшему.
 * @param value Новое значение QSpinBox.
 */
void VHWidgetGGUFPackCtl::OnBlockSizeChanged(int value)
{
    static const int kAllowed[] = {256, 512, 1024, 2048};
    constexpr int kCount = static_cast<int>(sizeof(kAllowed) / sizeof(kAllowed[0]));

    if (value == m_lastBlockSize)
        return;

    const int previous = m_lastBlockSize;
    int target = value;

    if (std::abs(value - m_lastBlockSize) == 1)
    {
        // Шаг стрелками/колесом/кнопками: переходим к соседнему значению.
        if (value > m_lastBlockSize)
        {
            for (int i = 0; i < kCount; ++i)
            {
                if (kAllowed[i] > m_lastBlockSize)
                {
                    target = kAllowed[i];
                    break;
                }
            }
        }
        else
        {
            for (int i = kCount - 1; i >= 0; --i)
            {
                if (kAllowed[i] < m_lastBlockSize)
                {
                    target = kAllowed[i];
                    break;
                }
            }
        }
    }
    else
    {
        // Произвольный ввод: выбираем ближайшее допустимое значение.
        int bestDiff = std::abs(kAllowed[0] - value);
        for (int i = 1; i < kCount; ++i)
        {
            const int diff = std::abs(kAllowed[i] - value);
            if (diff < bestDiff)
            {
                bestDiff = diff;
                target = kAllowed[i];
            }
        }
    }

    m_lastBlockSize = target;

    if (target != value)
    {
        QSignalBlocker blocker(m_blockSizeSpin);
        m_blockSizeSpin->setValue(target);
    }

    if (target != previous)
        emit arraysCountChanged(target);
}

/**
 * @brief Возвращает текущее значение QSpinBox ArraysCount.
 * @return Значение размера блока (256 / 512 / 1024 / 2048).
 */
int VHWidgetGGUFPackCtl::arraysCount() const
{
    return m_blockSizeSpin->value();
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_pack_ctl/wdg_pack_ctl.cpp
 * Revision         : 0.2.2
 * Content size     : 6964
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : a5d15306ee1597984a018a3321bff885
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */