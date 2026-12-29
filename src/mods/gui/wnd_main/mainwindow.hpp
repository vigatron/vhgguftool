/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wnd_main/mainwindow.hpp
 * Content size  : 5286
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 8c5e90882337a2992e982d2c8769ca0b
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file mainwindow.hpp
 * @brief Главное окно графического интерфейса vhgguftool.
 */

#pragma once

#include <QMainWindow>

#include "aiplatform.hpp"
#include "mods/cli/cli.hpp"
#include "gguf/vhggufmodel/vhggufmodel.hpp"

#include <string>

class QTabWidget;
class QVBoxLayout;
class QWidget;
class VHWidgetGGUFMetadata;
class VHWidgetGGUFTensors;
class VHWidgetGGUFPackTensors;
class VHWidgetGGUFPackCtl;
class VHWidgetGGUFPackProcess;
class VHWidgetStatusBar;
class VHWidgetMenu;

/**
 * @brief Главное окно приложения vhgguftool на Qt6 Widgets.
 * @details Центральный виджет — QTabWidget с тремя вкладками:
 *          Meta Info, Tensors и Pack Tensors (выбор и упаковка
 *          2D BF16-тензоров; на вкладке Pack Tensors виджет
 *          VHWidgetGGUFPackCtl расположен под VHWidgetGGUFPackTensors).
 *          Создание элементов выполняется в CreateObjects(),
 *          формирование layout — в CreateLayout().
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Конструирует главное окно.
     * @details Создаёт центральный виджет и выполняет инициализацию:
     *          сканирование .gguf файла и обработку CLI-команды
     *          (если задана). В GUI-режиме (`-gui`) дополнительно
     *          формирует интерфейс. При ошибке код сохраняется
     *          и может быть получен через Run().
     * @param args Разобранные параметры командной строки.
     * @param parent Родительский виджет, если есть.
     */
    explicit MainWindow(const CLIArgs &args, QWidget *parent = nullptr);

    /**
     * @brief Деструктор главного окна.
     */
    ~MainWindow() override = default;

    /**
     * @brief Запускает приложение.
     * @details Если при инициализации произошла ошибка (scan GGUF или
     *          RunCommand), возвращает сохранённый код выхода
     *          (сообщение уже напечатано через `verrmsg`). Для
     *          CLI-режима (`args.cmd != "-gui"`) возвращает `vok`.
     *          В GUI-режиме показывает окно и запускает цикл событий Qt.
     * @return Код выхода приложения.
     */
    int Run();

private:
    /**
     * @brief Создаёт UI/GUI элементы главного окна.
     * @details Все элементы создаются через `new` и сохраняются в членах класса.
     * @param modelFile Имя файла модели для отображения в строке состояния.
     * @param metadataCount Количество записей Metadata.
     * @param tensorCount Количество тензоров.
     */
    void CreateObjects(const std::string &modelFile, u64 metadataCount, u64 tensorCount);

    /**
     * @brief Формирует layout главного окна из созданных компонентов.
     */
    void CreateLayout();

    /**
     * @brief Устанавливает начальный размер главного окна.
     * @details Если доступная область основного экрана вмещает 1200x900,
     *          окно получает размер 1200x900. Иначе остаётся текущий
     *          размер 800x600.
     */
    void ApplyStartupSize();

    /**
     * @brief Обрабатывает выбор "Load Model ..." в главном меню.
     * @details Открывает диалог выбора .gguf файла и загружает его через
     *          VHGGUFModel::Load() (старая модель при ошибке сохраняется).
     *          После успешной загрузки обновляет деревья
     *          Metadata/Tensors/PackTensors и строку состояния.
     */
    void onLoadModelRequested();

    /**
     * @brief Обрабатывает нажатие кнопки «Pack» в VHWidgetGGUFPackCtl.
     * @details Показывает окно процесса упаковки для текущей модели.
     */
    void onPackRequested();

    VHGGUFModel m_model;
    CLIArgs m_args;
    verr m_exitCode = vok;

    QTabWidget * m_tabWidget = nullptr;
    VHWidgetGGUFMetadata * m_metadataWidget = nullptr;
    VHWidgetGGUFTensors * m_tensorsWidget = nullptr;
    QWidget * m_packTabWidget = nullptr;
    QVBoxLayout * m_packTabLayout = nullptr;
    VHWidgetGGUFPackTensors * m_packTensorsWidget = nullptr;
    VHWidgetGGUFPackCtl * m_packCtlWidget = nullptr;
    VHWidgetGGUFPackProcess * m_packProcessWidget = nullptr;
    VHWidgetStatusBar * m_statusBar = nullptr;
    VHWidgetMenu * m_menuBar = nullptr;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wnd_main/mainwindow.hpp
 * Revision         : 0.2.2
 * Content size     : 5286
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 8c5e90882337a2992e982d2c8769ca0b
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */