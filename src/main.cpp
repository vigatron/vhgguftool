/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/main.cpp
 * Content size  : 776
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : bdfc0c29561f515984e4973cfbd7b931
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "main.hpp"

#include "mods/gui/wnd_main/mainwindow.hpp"

#include <QApplication>

/**
 * @brief Program entry point.
 * @param argc Argument count.
 * @param argv Argument values.
 * @return Exit code.
 * */
int main(int argc, char **argv)
{
    // Разбор коммандной строки
    CLIArgs cliargs;

    // Parse Command Line
    if (vok != ParseCLI(cliargs, argc, argv))
        return verrmsg(1, "Error: parsing CLI");

    // App Info Only
    if (cliargs.cmdVersion)
        return vok;

    // Запуск приложения: CLI-команда или GUI (параметр -gui)
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("vhgguftool"));

    MainWindow window(cliargs);
    return window.Run();
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/main.cpp
 * Revision         : 0.2.2
 * Content size     : 776
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : bdfc0c29561f515984e4973cfbd7b931
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */