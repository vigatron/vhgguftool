/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_menu/wdg_menu.cpp
 * Content size  : 1139
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 1bed8f231659d2c22ffc1b5c33ec843f
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_menu.cpp
 * @brief Реализация главного меню приложения.
 */

#include "wdg_menu.hpp"

#include <QAction>
#include <QMenu>

/**
 * @brief Конструирует меню.
 * @details Создаёт разделы "File" (Load Model ..., Exit) и "Info" (About).
 *          Действие "Load Model ..." подключено к сигналу loadModelRequested().
 * @param parent Родительский виджет, если есть.
 */
VHWidgetMenu::VHWidgetMenu(QWidget *parent)
    : QMenuBar(parent)
{
    // Раздел File.
    m_fileMenu = addMenu(QStringLiteral("File"));
    m_actionLoadModel = m_fileMenu->addAction(QStringLiteral("Load Model ..."));
    m_actionExit = m_fileMenu->addAction(QStringLiteral("Exit"));

    // Раздел Info.
    m_infoMenu = addMenu(QStringLiteral("Info"));
    m_actionAbout = m_infoMenu->addAction(QStringLiteral("About"));

    // Выбор "Load Model ..." -> сигнал для обработчика в MainWindow.
    connect(m_actionLoadModel, &QAction::triggered,
            this, &VHWidgetMenu::loadModelRequested);
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_menu/wdg_menu.cpp
 * Revision         : 0.2.2
 * Content size     : 1139
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 1bed8f231659d2c22ffc1b5c33ec843f
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */