/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/iconsdb/vhiconsdb.hpp
 * Content size  : 2303
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 58432632b261b45c28882909c2aa230a
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file vhiconsdb.hpp
 * @brief База встроенных SVG-иконок приложения.
 */

#pragma once

#include <QIcon>

#include <cstddef>
#include <cstdint>

/**
 * @brief База встроенных SVG-иконок, запакованных из папки `icons`.
 * @details Файлы `icons/icon<XX><name>.svg` автоматически пакуются
 *          скриптом `scripts/generate_icons.py` в `vhiconsdb.cpp`.
 *          Доступ к иконке выполняется по id, равному `<name>`
 *          (например `layers`, `type`, `package`).
 */
class VHIconsDB
{
public:
    /**
     * @brief Возвращает иконку по её id.
     * @param id Идентификатор иконки (например `layers`).
     * @return QIcon; пустая иконка, если id не найден или SVG не загрузился.
     */
    static QIcon GetIcon(const char *id);

    /**
     * @brief Проверяет наличие иконки с указанным id.
     * @param id Идентификатор иконки.
     * @return true, если иконка найдена.
     */
    static bool HasIcon(const char *id);

    /**
     * @brief Возвращает SVG-данные иконки по её id.
     * @param id Идентификатор иконки.
     * @param size Размер данных в байтах (устанавливается в 0, если не найдено).
     * @return Указатель на данные SVG или nullptr, если иконка не найдена.
     */
    static const std::uint8_t *GetSvgData(const char *id, std::size_t &size);

private:
    /**
     * @brief Запись таблицы встроенных иконок.
     */
    struct IconRecord
    {
        const char *id;
        const std::uint8_t *data;
        std::size_t size;
    };

    /**
     * @brief Ищет запись иконки по id.
     * @param id Идентификатор иконки.
     * @return Указатель на запись или nullptr, если id не найден.
     */
    static const IconRecord *Find(const char *id);

    static const IconRecord s_icons[];
    static const std::size_t s_iconCount;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/iconsdb/vhiconsdb.hpp
 * Revision         : 0.2.2
 * Content size     : 2303
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 58432632b261b45c28882909c2aa230a
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */