/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/pushk_caller/vhpushkcaller.cpp
 * Content size  : 8818
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : c3d9abdfc2b0dc1dfd3592a7289f89df
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file vhpushkcaller.cpp
 * @brief Реализация обертки над внешним бинарником pushk2.
 */

#include "vhpushkcaller.hpp"

#include <QProcess>
#include <QStandardPaths>
#include <QDir>
#include <QFileInfo>

namespace {

/**
 * @brief Очищает содержимое папки и создаёт её заново.
 * @param folder Путь к папке логов/рабочих файлов pushk2.
 * @return true при успехе.
 */
bool ResetLogFolder(const QString &folder)
{
    QDir dir(folder);
    if (dir.exists()) {
        if (!dir.removeRecursively())
            return false;
    }
    return QDir().mkpath(folder);
}

} // namespace

/**
 * @brief Конструирует обертку.
 */
VHPushKCaller::VHPushKCaller() = default;

/**
 * @brief Деструктор.
 */
VHPushKCaller::~VHPushKCaller() = default;

/**
 * @brief Проверяет, доступен ли бинарник pushk2 в системе.
 * @return true, если бинарник найден и исполняем.
 */
bool VHPushKCaller::isAvailable()
{
    return !pushk2Path().isEmpty();
}

/**
 * @brief Возвращает путь к найденному бинарнику pushk2.
 * @return Путь к pushk2 или пустая строка, если не найден.
 */
QString VHPushKCaller::pushk2Path()
{
    return findPushk2();
}

/**
 * @brief Ищет бинарник pushk2 в системе.
 * @details Порядок поиска:
 *          1. Переменная окружения PATH (через QStandardPaths::findExecutable).
 *          2. $HOME/bin/pushk2 — бинарник как файл.
 *          3. $HOME/bin/pushk2/pushk2 — бинарник внутри папки $HOME/bin/pushk2/.
 *          4. Текущая рабочая директория (./pushk2).
 *          Каждый кандидат проверяется как исполняемый обычный файл
 *          (isFile() && isExecutable()), чтобы не принять каталог за бинарник.
 * @return Путь к pushk2 или пустая строка.
 */
QString VHPushKCaller::findPushk2()
{
    // 1. Поиск в PATH.
    QString path = QStandardPaths::findExecutable(QStringLiteral("pushk2"));
    if (!path.isEmpty() && QFileInfo(path).isFile() && QFileInfo(path).isExecutable())
        return path;

    // 2. Стандартное место установки pushk2: $HOME/bin/pushk2 (файл).
    const QString homePushk2 = QDir::homePath() + QLatin1String("/bin/pushk2");
    if (QFileInfo(homePushk2).isFile() && QFileInfo(homePushk2).isExecutable())
        return homePushk2;

    // 3. Бинарник внутри папки $HOME/bin/pushk2/: $HOME/bin/pushk2/pushk2.
    const QString homePushk2DirBinary =
        QDir::homePath() + QLatin1String("/bin/pushk2/pushk2");
    if (QFileInfo(homePushk2DirBinary).isFile() &&
        QFileInfo(homePushk2DirBinary).isExecutable())
        return homePushk2DirBinary;

    // 4. Текущая директория.
    const QString localPushk2 = QDir::currentPath() + QLatin1String("/pushk2");
    if (QFileInfo(localPushk2).isFile() && QFileInfo(localPushk2).isExecutable())
        return localPushk2;

    return QString();
}

/**
 * @brief Упаковывает файл в контейнер .pushk.
 */
bool VHPushKCaller::packFile(const QString &srcFile, const QString &dstFile,
                             const QString &userHint,
                             const QString &toolsFolder,
                             const QString &logFolder)
{
    m_lastError.clear();

    const QString pushk2 = findPushk2();
    if (pushk2.isEmpty()) {
        m_lastError =
            QStringLiteral("pushk2 не найден в системе. Установите его в $HOME/bin/pushk2 "
                           "или $HOME/bin/pushk2/pushk2, либо убедитесь, что бинарник "
                           "доступен в PATH.");
        return false;
    }

    QFileInfo srcInfo(srcFile);
    if (!srcInfo.exists() || !srcInfo.isFile()) {
        m_lastError = QStringLiteral("Исходный файл не существует: %1").arg(srcFile);
        return false;
    }

    QStringList args;
    args << QStringLiteral("-pack");
    args << QStringLiteral("-srcfile") << srcFile;

    QString outFile = dstFile;
    if (outFile.isEmpty())
        outFile = srcFile + QStringLiteral(".pushk");
    args << QStringLiteral("-dstfile") << outFile;

    if (!userHint.isEmpty())
        args << userHint;

    if (!toolsFolder.isEmpty())
        args << QStringLiteral("-toolsfolder") << toolsFolder;

    if (!logFolder.isEmpty()) {
        if (!ResetLogFolder(logFolder)) {
            m_lastError = QStringLiteral("Ошибка: не удалось очистить папку логов %1")
                              .arg(logFolder);
            return false;
        }
        args << QStringLiteral("-logfolder") << logFolder;
    }

    QString output;
    const bool ok = runPushk2(args, &output);
    if (!ok) {
        m_lastError = QStringLiteral("Ошибка упаковки pushk2: %1\n%2")
                          .arg(srcFile, output);
        return false;
    }
    return true;
}

/**
 * @brief Распаковывает файл .pushk в исходный файл.
 */
bool VHPushKCaller::unpackFile(const QString &srcFile, const QString &dstFile,
                               const QString &toolsFolder,
                               const QString &logFolder)
{
    m_lastError.clear();

    const QString pushk2 = findPushk2();
    if (pushk2.isEmpty()) {
        m_lastError =
            QStringLiteral("pushk2 не найден в системе. Установите его в $HOME/bin/pushk2 "
                           "или $HOME/bin/pushk2/pushk2, либо убедитесь, что бинарник "
                           "доступен в PATH.");
        return false;
    }

    QFileInfo srcInfo(srcFile);
    if (!srcInfo.exists() || !srcInfo.isFile()) {
        m_lastError = QStringLiteral("Исходный файл не существует: %1").arg(srcFile);
        return false;
    }

    QStringList args;
    args << QStringLiteral("-unpack");
    args << QStringLiteral("-srcfile") << srcFile;

    QString outFile = dstFile;
    if (outFile.isEmpty()) {
        QString base = srcInfo.completeBaseName(); // убираем .pushk
        if (base.isEmpty())
            base = srcInfo.baseName();
        outFile = srcInfo.absolutePath() + QDir::separator() + base;
    }
    args << QStringLiteral("-dstfile") << outFile;

    if (!toolsFolder.isEmpty())
        args << QStringLiteral("-toolsfolder") << toolsFolder;

    if (!logFolder.isEmpty()) {
        if (!ResetLogFolder(logFolder)) {
            m_lastError = QStringLiteral("Ошибка: не удалось очистить папку логов %1")
                              .arg(logFolder);
            return false;
        }
        args << QStringLiteral("-logfolder") << logFolder;
    }

    QString output;
    const bool ok = runPushk2(args, &output);
    if (!ok) {
        m_lastError = QStringLiteral("Ошибка распаковки pushk2: %1\n%2")
                          .arg(srcFile, output);
        return false;
    }
    return true;
}

/**
 * @brief Возвращает текст последней ошибки.
 */
QString VHPushKCaller::lastError() const
{
    return m_lastError;
}

/**
 * @brief Запускает pushk2 с указанными аргументами и ждет завершения.
 */
bool VHPushKCaller::runPushk2(const QStringList &args, QString *output)
{
    QProcess process;
    process.setProgram(findPushk2());
    process.setArguments(args);

    // Запускаем синхронно, ждем завершения (без ограничения по времени —
    // pushk2 может работать долго на больших файлах).
    process.start();
    if (!process.waitForStarted()) {
        if (output)
            *output = QStringLiteral("Не удалось запустить pushk2.");
        return false;
    }

    if (!process.waitForFinished()) {
        process.kill();
        process.waitForFinished();
        if (output)
            *output = QStringLiteral("pushk2 не завершился в отведенное время.");
        return false;
    }

    if (output) {
        const QByteArray stdOut = process.readAllStandardOutput();
        const QByteArray stdErr = process.readAllStandardError();
        *output = QString::fromLocal8Bit(stdOut) + QString::fromLocal8Bit(stdErr);
    }

    return process.exitCode() == 0;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/pushk_caller/vhpushkcaller.cpp
 * Revision         : 0.2.2
 * Content size     : 8818
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : c3d9abdfc2b0dc1dfd3592a7289f89df
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */