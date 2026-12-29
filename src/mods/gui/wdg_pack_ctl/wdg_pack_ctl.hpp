/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_pack_ctl/wdg_pack_ctl.hpp
 * Content size  : 3883
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 9a31d4e11b2574262baac541976ae4d9
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_pack_ctl.hpp
 * @brief Виджет управления упаковкой 2D BF16-тензоров модели gguf.
 */

#pragma once

#include <QWidget>

#include <QString>

class QGroupBox;
class QHBoxLayout;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QVBoxLayout;

/**
 * @brief Виджет управления упаковкой 2D BF16-тензоров модели gguf.
 * @details Главный элемент — QGroupBox с заголовком "Pack Control",
 *          внутри которого layout разделён на левую (пустую) и правую
 *          части (50% / 50%). Все элементы управления размещены в правой части:
 *          QLabel «Part Size:», QSpinBox со значениями 256 / 512 / 1024 / 2048
 *          (по умолчанию 512), кнопка «Pack» и кнопка «Test».
 */
class VHWidgetGGUFPackCtl : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Конструирует виджет.
     * @param parent Родительский виджет, если есть.
     */
    explicit VHWidgetGGUFPackCtl(QWidget *parent = nullptr);

    /**
     * @brief Деструктор.
     */
    ~VHWidgetGGUFPackCtl() override = default;

    /**
     * @brief Возвращает текущее значение QSpinBox ArraysCount.
     * @return Значение размера блока (256 / 512 / 1024 / 2048).
     */
    int arraysCount() const;

signals:
    /**
     * @brief Сигнал об изменении значения QSpinBox ArraysCount.
     * @param count Новое допустимое значение размера блока.
     */
    void arraysCountChanged(int count);

    /**
     * @brief Сигнал запроса запуска упаковки (нажатие кнопки «Pack»).
     * @details Сигнал только показывает окно процесса. Сам процесс
     *          компрессии стартует только после нажатия кнопки «Start»
     *          в VHWidgetGGUFPackProcess.
     */
    void packRequested();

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
     * @brief Приводит значение QSpinBox к допустимому набору размеров блока X.
     * @details Допустимые значения: 256, 512, 1024, 2048. Шаг на 1
     *          (стрелки, колесо, кнопки) переводит к соседнему допустимому
     *          значению в направлении шага; произвольный ввод — к ближайшему.
     * @param value Новое значение QSpinBox.
     */
    void OnBlockSizeChanged(int value);

    QVBoxLayout * m_layout = nullptr;
    QGroupBox * m_box = nullptr;
    QVBoxLayout * m_boxLayout = nullptr;
    QHBoxLayout * m_splitLayout = nullptr;
    QWidget * m_leftPanel = nullptr;   ///< левая часть (пустая, резерв)
    QWidget * m_rightPanel = nullptr;  ///< правая часть — все элементы управления
    QVBoxLayout * m_leftPanelLayout = nullptr;
    QHBoxLayout * m_rightPanelLayout = nullptr;
    QLabel * m_blockSizeLabel = nullptr;
    QSpinBox * m_blockSizeSpin = nullptr;
    QPushButton * m_packButton = nullptr;
    QPushButton * m_testButton = nullptr;
    int m_lastBlockSize = 512;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_pack_ctl/wdg_pack_ctl.hpp
 * Revision         : 0.2.2
 * Content size     : 3883
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 9a31d4e11b2574262baac541976ae4d9
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */