/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/pushk_caller/vhpushkcaller.hpp
 * Content size  : 6366
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : ad0dcbdd5b8137ae2f75abbb73d2dd27
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file vhpushkcaller.hpp
 * @brief Обертка над внешним бинарником pushk2 (компрессия / декомпрессия).
 */

#pragma once

#include <QString>
#include <QStringList>

/**
 * @brief Обертка над утилитой pushk2 для упаковки / распаковки файлов.
 * @details Позволяет:
 *          - определять наличие бинарника pushk2 в системе;
 *          - упаковывать файл (.bf16 и др.) в контейнер .pushk;
 *          - распаковывать файл .pushk обратно в исходный файл.
 *          Все операции выполняются через запуск внешнего процесса pushk2
 *          с соответствующими аргументами командной строки.
 *
 * Интерфейс pushk2 (см. https://github.com/vigatron/pushk/tree/main/pushk):
 *
 *   pushk2 -pack|-unpack -srcfile <file> [-dstfile <file>]
 *          [-toolsfolder <dir>] [-userhint-bf16array] [-logfolder <dir>]
 *
 * Пример упаковки BF16-массива:
 *   pushk2 -pack -srcfile data.bf16 -dstfile data.bf16.pushk -userhint-bf16array
 *
 * Пример распаковки:
 *   pushk2 -unpack -srcfile data.bf16.pushk -dstfile data.bf16
 */
class VHPushKCaller
{
public:
    /**
     * @brief Конструирует обертку. Путь к pushk2 определяется автоматически
     *        при первом вызове isAvailable() или pack/unpack.
     */
    VHPushKCaller();

    /**
     * @brief Деструктор.
     */
    ~VHPushKCaller();

    VHPushKCaller(const VHPushKCaller &) = delete;
    VHPushKCaller &operator=(const VHPushKCaller &) = delete;

    /**
     * @brief Проверяет, доступен ли бинарник pushk2 в системе.
     * @details Ищет pushk2 в PATH, затем в $HOME/bin/pushk2 (как файл),
     *          затем в $HOME/bin/pushk2/pushk2 (внутри папки), затем в
     *          текущей директории.
     * @return true, если бинарник найден и исполняем.
     */
    static bool isAvailable();

    /**
     * @brief Возвращает путь к найденному бинарнику pushk2.
     * @return Путь к pushk2 или пустая строка, если не найден.
     */
    static QString pushk2Path();

    /**
     * @brief Упаковывает файл в контейнер .pushk.
     * @param srcFile Путь к исходному файлу (например, .bf16).
     * @param dstFile Путь к выходному файлу .pushk. Если пуст —
     *        используется <srcFile>.pushk.
     * @param userHint Подсказка типа данных для pushk2
     *        (например, "-userhint-bf16array"). Может быть пустой.
     * @param toolsFolder Папка с внешними инструментами pushk2
     *        (передается через -toolsfolder). Может быть пустой.
     * @param logFolder Папка логов/рабочих файлов pushk2 (передается через
     *        -logfolder). Перед вызовом её содержимое очищается и папка
     *        создаётся заново. Может быть пустой.
     * @return true при успешном завершении pushk2 (код выхода 0).
     * @see unpackFile()
     */
    bool packFile(const QString &srcFile, const QString &dstFile = QString(),
                  const QString &userHint = QString(),
                  const QString &toolsFolder = QString(),
                  const QString &logFolder = QString());

    /**
     * @brief Распаковывает файл .pushk в исходный файл.
     * @param srcFile Путь к файлу .pushk.
     * @param dstFile Путь к выходному файлу. Если пуст — имя берется
     *        из srcFile без расширения .pushk.
     * @param toolsFolder Папка с внешними инструментами pushk2
     *        (передается через -toolsfolder). Может быть пустой.
     * @param logFolder Папка логов/рабочих файлов pushk2 (передается через
     *        -logfolder). Перед вызовом её содержимое очищается и папка
     *        создаётся заново. Может быть пустой.
     * @return true при успешном завершении pushk2 (код выхода 0).
     * @see packFile()
     */
    bool unpackFile(const QString &srcFile, const QString &dstFile = QString(),
                    const QString &toolsFolder = QString(),
                    const QString &logFolder = QString());

    /**
     * @brief Возвращает текст последней ошибки.
     * @return Описание ошибки или пустая строка, если ошибок не было.
     */
    QString lastError() const;

private:
    /**
     * @brief Ищет бинарник pushk2 в системе.
     * @details Проверяет PATH, $HOME/bin/pushk2, $HOME/bin/pushk2/pushk2
     *          и текущую директорию; кандидат должен быть исполняемым файлом.
     * @return Путь к pushk2 или пустая строка.
     */
    static QString findPushk2();

    /**
     * @brief Запускает pushk2 с указанными аргументами и ждет завершения.
     * @param args Аргументы командной строки pushk2 (без имени бинарника).
     * @param output Если не nullptr — в него записывается stdout/stderr.
     * @return true, если процесс завершился с кодом 0.
     */
    bool runPushk2(const QStringList &args, QString *output = nullptr);

    QString m_pushk2Path;    ///< Кэшированный путь к pushk2
    QString m_lastError;     ///< Текст последней ошибки
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/pushk_caller/vhpushkcaller.hpp
 * Revision         : 0.2.2
 * Content size     : 6366
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : ad0dcbdd5b8137ae2f75abbb73d2dd27
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */