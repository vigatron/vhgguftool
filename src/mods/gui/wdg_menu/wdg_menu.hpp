/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_menu/wdg_menu.hpp
 * Content size  : 1219
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 8694fc46ea035cfd7f42fc0c110213dc
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_menu.hpp
 * @brief Главное меню приложения.
 */

#pragma once

#include <QMenuBar>

class QMenu;
class QAction;

/**
 * @brief Главное меню приложения.
 * @details Содержит разделы "File" (Load Model ..., Exit) и "Info" (About).
 *          Выбор "Load Model ..." порождает сигнал loadModelRequested().
 *          Действия Exit и About пока не подключены к обработчикам.
 */
class VHWidgetMenu : public QMenuBar
{
    Q_OBJECT

public:
    /**
     * @brief Конструирует меню.
     * @param parent Родительский виджет, если есть.
     */
    explicit VHWidgetMenu(QWidget *parent = nullptr);

    /**
     * @brief Деструктор.
     */
    ~VHWidgetMenu() override = default;

signals:
    /**
     * @brief Сигнал о выборе действия "Load Model ..." в разделе File.
     */
    void loadModelRequested();

private:
    QMenu * m_fileMenu = nullptr;
    QMenu * m_infoMenu = nullptr;
    QAction * m_actionLoadModel = nullptr;
    QAction * m_actionExit = nullptr;
    QAction * m_actionAbout = nullptr;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_menu/wdg_menu.hpp
 * Revision         : 0.2.2
 * Content size     : 1219
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 8694fc46ea035cfd7f42fc0c110213dc
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */