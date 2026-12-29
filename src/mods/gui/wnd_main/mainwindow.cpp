/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wnd_main/mainwindow.cpp
 * Content size  : 10763
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 9e710f4fc7f602379c9357e360b9c8f4
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file mainwindow.cpp
 * @brief Реализация главного окна графического интерфейса.
 */

#include "mainwindow.hpp"

#include "gguf/vhgguf.hpp"
#include "gguf/vhggufmodel/vhggufmodel.hpp"
#include "iconsdb/vhiconsdb.hpp"
#include "version_vhgguftool.h"

#include "mods/scan/scan.hpp"
#include "mods/cmds/cmd_run_commands.hpp"

#include "wdg_metadata/wdg_metadata.hpp"
#include "wdg_tensors/wdg_tensors.hpp"
#include "wdg_pack_tensors/wdg_pack_tensors.hpp"
#include "wdg_pack_ctl/wdg_pack_ctl.hpp"
#include "wdg_pack_process/wdg_pack_process.hpp"
#include "wdg_statusbar/wdg_statusbar.hpp"
#include "wdg_menu/wdg_menu.hpp"

#include <QApplication>
#include <QCursor>
#include <QFileDialog>
#include <QFileInfo>
#include <QGuiApplication>
#include <QMessageBox>
#include <QRect>
#include <QScreen>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>

/**
 * @brief Конструирует главное окно.
 * @details Создаёт центральный виджет и выполняет инициализацию:
 *          сканирование .gguf файла и обработку CLI-команды
 *          (если задана). В GUI-режиме (`-gui`) дополнительно
 *          формирует интерфейс. При ошибке код сохраняется
 *          и может быть получен через Run().
 *          Создание элементов выполняется в CreateObjects(),
 *          формирование layout — в CreateLayout().
 * @param args Разобранные параметры командной строки.
 * @param parent Родительский виджет, если есть.
 */
MainWindow::MainWindow(const CLIArgs &args, QWidget *parent)
    : QMainWindow(parent)
{
    m_args = args;

    setWindowTitle(QStringLiteral("vhgguftool v%1")
                       .arg(QString::fromStdString(VHGetVersionString())));
    ApplyStartupSize();

    if (m_args.modelFileName.size())
    {

        // Analise GGUF
        VHGGUF gguf;
        if (vok != Scan_GGUF_File(gguf, m_args))
        {
            m_exitCode = verrmsg(2, "Error: .gguf model scan failed");
            return;
        }

        // run application
        if (vok != RunCommand(gguf, m_args))
        {
            m_exitCode = verrmsg(3, "RunCommand() failed");
            return;
        }

        // В GUI-режиме передаём уже просканированную модель во владение VHGGUFModel.
        if (m_args.cmdGUI)
            m_model.Adopt(std::move(gguf), m_args.modelFileName);
    }

    // CLI-режим (без -gui): интерфейс не строим
    if (!m_args.cmdGUI)
    {

        return;
    }

    // Подсчёт параметров для строки состояния.
    const u64 metadataCount = m_model.get_metadata_count();
    const u64 tensorCount = m_model.get_tensor_count();

    CreateObjects(m_args.modelFileName, metadataCount, tensorCount);
    CreateLayout();
    setCentralWidget(m_tabWidget);

    // ArraysCount (QSpinBox) управляет расчётом колонки Parts в дереве.
    connect(m_packCtlWidget, &VHWidgetGGUFPackCtl::arraysCountChanged,
            m_packTensorsWidget, &VHWidgetGGUFPackTensors::setArraysCount);
    m_packTensorsWidget->setArraysCount(m_packCtlWidget->arraysCount());

    // Запуск процесса упаковки по кнопке «Pack».
    connect(m_packCtlWidget, &VHWidgetGGUFPackCtl::packRequested,
            this, &MainWindow::onPackRequested);

    // Наполняем виджеты данными модели.
    m_metadataWidget->setModel(&m_model);
    m_tensorsWidget->setModel(&m_model);
    m_packTensorsWidget->setModel(&m_model);

    // Строка состояния и главное меню.
    setStatusBar(m_statusBar);
    setMenuBar(m_menuBar);

    // Перезагрузка модели через меню "Load Model ...".
    connect(m_menuBar, &VHWidgetMenu::loadModelRequested,
            this, &MainWindow::onLoadModelRequested);
}

/**
 * @brief Запускает приложение.
 * @details Если при инициализации произошла ошибка (scan GGUF или
 *          RunCommand), возвращает сохранённый код выхода
 *          (сообщение уже напечатано через `verrmsg`). Для
 *          CLI-режима (`args.cmd != "-gui"`) возвращает `vok`.
 *          В GUI-режиме показывает окно и запускает цикл событий Qt.
 * @return Код выхода приложения.
 */
int MainWindow::Run()
{
    if (m_exitCode != vok)
        return static_cast<int>(m_exitCode);

    // CLI-режим: обработка выполнена в конструкторе
    if (!m_args.cmdGUI)
        return static_cast<int>(vok);

    show();
    return QApplication::exec();
}

/**
 * @brief Создаёт UI/GUI элементы главного окна.
 * @details Все элементы создаются через `new` и сохраняются в членах класса.
 * @param modelFile Имя файла модели для отображения в строке состояния.
 * @param metadataCount Количество записей Metadata.
 * @param tensorCount Количество тензоров.
 */
void MainWindow::CreateObjects(const std::string &modelFile, u64 metadataCount,
                               u64 tensorCount)
{
    // Центральный виджет — вкладки.
    m_tabWidget = new QTabWidget(this);

    // Три вкладки внутри QTabWidget.
    m_metadataWidget = new VHWidgetGGUFMetadata(m_tabWidget);
    m_tensorsWidget = new VHWidgetGGUFTensors(m_tabWidget);

    // Вкладка Pack Tensors: дерево тензоров, под ним — управление упаковкой.
    m_packTabWidget = new QWidget(m_tabWidget);
    m_packTabLayout = new QVBoxLayout(m_packTabWidget);
    m_packTensorsWidget = new VHWidgetGGUFPackTensors(m_packTabWidget);
    m_packCtlWidget = new VHWidgetGGUFPackCtl(m_packTabWidget);

    // Отдельное окно процесса упаковки: создаётся скрытым, в layout не входит.
    m_packProcessWidget = new VHWidgetGGUFPackProcess(this);
    m_packProcessWidget->setSourceWidgets(m_packTensorsWidget, m_packCtlWidget);

    // Строка состояния с моделью, количеством metadata и tensors.
    m_statusBar = new VHWidgetStatusBar(modelFile, metadataCount, tensorCount, this);

    // Главное меню.
    m_menuBar = new VHWidgetMenu(this);
}

/**
 * @brief Формирует layout главного окна из созданных компонентов.
 */
void MainWindow::CreateLayout()
{
    m_tabWidget->addTab(m_metadataWidget, VHIconsDB::GetIcon("info"),
                        QStringLiteral("Meta Info"));
    m_tabWidget->addTab(m_tensorsWidget, VHIconsDB::GetIcon("menu"),
                        QStringLiteral("Tensors"));
    m_packTabLayout->setContentsMargins(0, 0, 0, 0);
    m_packTabLayout->addWidget(m_packTensorsWidget, 1);
    m_packTabLayout->addWidget(m_packCtlWidget);
    m_tabWidget->addTab(m_packTabWidget, VHIconsDB::GetIcon("package"),
                        QStringLiteral("Pack Tensors"));
}

/**
 * @brief Устанавливает начальный размер главного окна.
 * @details Если доступная область основного экрана вмещает 1200x900,
 *          окно получает размер 1200x900. Иначе остаётся текущий
 *          размер 800x600.
 */
void MainWindow::ApplyStartupSize()
{
    constexpr int kDefaultWidth = 800;
    constexpr int kDefaultHeight = 600;
    constexpr int kPreferredWidth = 1200;
    constexpr int kPreferredHeight = 900;

    resize(kDefaultWidth, kDefaultHeight);

    const QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen)
        return;

    const QRect avail = screen->availableGeometry();
    if (avail.width() >= kPreferredWidth && avail.height() >= kPreferredHeight)
        resize(kPreferredWidth, kPreferredHeight);
}

/**
 * @brief Обрабатывает выбор "Load Model ..." в главном меню.
 * @details Открывает диалог выбора .gguf файла и загружает его через
 *          VHGGUFModel::Load(). При ошибке загрузки текущая модель остаётся
 *          без изменений. После успешной загрузки обновляет деревья
 *          Metadata/Tensors/PackTensors и строку состояния.
 */
void MainWindow::onLoadModelRequested()
{
    const QString startDir =
        QFileInfo(QString::fromStdString(m_args.modelFileName)).absolutePath();

    const QString fileName = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("Load Model ..."),
        startDir,
        QStringLiteral("GGUF files (*.gguf);;All files (*)"));

    // Пользователь отменил выбор.
    if (fileName.isEmpty())
        return;

    const std::string modelPath = fileName.toStdString();

    // Загружаем атомарно: при ошибке текущая модель останется нетронутой.
    QApplication::setOverrideCursor(Qt::WaitCursor);
    const verr loadResult = m_model.Load(modelPath);
    QApplication::restoreOverrideCursor();

    if (vok != loadResult)
    {
        QMessageBox::critical(
            this,
            QStringLiteral("Load Model ..."),
            QStringLiteral("Failed to load model:\n%1\n\nThe current model is unchanged.")
                .arg(fileName));
        return;
    }

    m_args.modelFileName = modelPath;

    // Обновляем деревья и строку состояния новой моделью.
    m_metadataWidget->setModel(&m_model);
    m_tensorsWidget->setModel(&m_model);
    m_packTensorsWidget->setModel(&m_model);
    m_statusBar->setModelInfo(m_args.modelFileName,
                              m_model.get_metadata_count(),
                              m_model.get_tensor_count());
}

/**
 * @brief Обрабатывает нажатие кнопки «Pack» в VHWidgetGGUFPackCtl.
 * @details Показывает окно процесса упаковки для текущей модели.
 */
void MainWindow::onPackRequested()
{
    m_packProcessWidget->StartProcess(&m_model);
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wnd_main/mainwindow.cpp
 * Revision         : 0.2.2
 * Content size     : 10763
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 9e710f4fc7f602379c9357e360b9c8f4
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */