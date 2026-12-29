/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gguf/vhggufmodel/vhggufmodel.hpp
 * Content size  : 6639
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 9d07e4869f50806ac85504a4a8212fe4
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file vhggufmodel.hpp
 * @brief Доменная модель загруженного GGUF-файла для приложения и GUI.
 */

#pragma once

#include "aiplatform.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class VHGGUF;
class VHGUFFMetaInfo;
class VHGUFFTensor;

/**
 * @brief Главная доменная модель проекта, не зависящая от GUI.
 * @details Владеет низкоуровневым reader-объектом VHGGUF и предоставляет
 *          прикладной API для доступа к metadata и тензорам. Сырые данные
 *          тензоров не загружаются в память при открытии модели, а читаются
 *          по требованию через методы Read*().
 *          Внутренний VHGGUF наружу не отдаётся.
 */
class VHGGUFModel
{
public:
    /**
     * @brief Создаёт пустую незагруженную модель.
     */
    VHGGUFModel();

    /**
     * @brief Деструктор.
     */
    ~VHGGUFModel();

    VHGGUFModel(const VHGGUFModel &) = delete;
    VHGGUFModel &operator=(const VHGGUFModel &) = delete;

    /**
     * @brief Загружает GGUF-файл по пути.
     * @details Сканирует файл во временный VHGGUF. При успехе текущая модель
     *          атомарно заменяется новой; при ошибке прежняя модель остаётся
     *          без изменений.
     * @param fileName Путь к .gguf файлу.
     * @return `vok` при успехе, код ошибки иначе.
     */
    verr Load(const std::string &fileName);

    /**
     * @brief Принимает уже просканированный VHGGUF во владение.
     * @details Используется, когда файл уже был открыт внешним конвейером
     *          (например, CLI-командами). Обновляет путь и отображаемое имя.
     * @param gguf Просканированный GGUF-reader.
     * @param fileName Путь к файлу модели.
     */
    void Adopt(VHGGUF &&gguf, const std::string &fileName);

    /**
     * @brief Проверяет, загружена ли модель.
     * @return `true`, если модель загружена.
     */
    bool is_loaded() const;

    /**
     * @brief Возвращает путь к файлу модели.
     * @return Путь, переданный при загрузке.
     */
    const std::string &file_path() const;

    /**
     * @brief Возвращает отображаемое имя модели.
     * @details Берётся из metadata `general.name`, а при его отсутствии —
     *          имя файла модели.
     * @return Отображаемое имя.
     */
    const std::string &display_name() const;

    /** @brief Возвращает количество записей metadata. */
    u64 get_metadata_count() const;

    /** @brief Возвращает количество тензоров. */
    u64 get_tensor_count() const;

    /** @brief Возвращает абсолютное смещение начала секции данных. */
    u64 get_data_start() const;

    /**
     * @brief Возвращает metadata-запись по индексу.
     * @param idx Индекс записи.
     * @return Константная ссылка на запись.
     */
    const VHGUFFMetaInfo &GetMeta(std::size_t idx) const;

    /**
     * @brief Возвращает дескриптор тензора по индексу.
     * @param idx Индекс тензора.
     * @return Константная ссылка на дескриптор.
     */
    const VHGUFFTensor &GetTensor(std::size_t idx) const;

    /**
     * @brief Ищет metadata-запись по ключу.
     * @param key Ключ metadata.
     * @param presult Выходной индекс записи.
     * @return `true`, если запись найдена.
     */
    bool FindMetaID(const std::string &key, size_t *presult) const;

    /**
     * @brief Ищет тензор по имени.
     * @param keydesc Имя тензора.
     * @param presult Выходной индекс тензора.
     * @return `true`, если тензор найден.
     */
    bool FindTensorID(const std::string &keydesc, size_t *presult) const;

    /**
     * @brief Читает сырые байты значения metadata.
     * @param idx Индекс metadata-записи.
     * @param out Выходной буфер.
     * @return `true` при успехе.
     */
    bool ReadMetaData(std::size_t idx, std::vector<uint8_t> &out);

    /**
     * @brief Читает сырые байты тензора по индексу.
     * @details Семантика параметров соответствует VHGGUF::ReadTensorBytes().
     * @param tensorIndex Индекс тензора в модели.
     * @param from_layer Начальный слой (строка).
     * @param layers_count Количество слоёв (0 — все оставшиеся).
     * @return Прочитанные байты; пустой вектор при ошибке.
     */
    std::vector<uint8_t> ReadTensorBytes(std::size_t tensorIndex,
                                         size_t from_layer,
                                         size_t layers_count);

    /**
     * @brief Читает содержимое 16-битного тензора как BF16/F16-значения.
     * @param tensorIndex Индекс тензора в модели.
     * @param from_layer Начальный слой (строка).
     * @param layers_count Количество слоёв (0 — все оставшиеся).
     * @return Прочитанные значения; пустой вектор при ошибке.
     */
    std::vector<uint16_t> ReadTensorContent(std::size_t tensorIndex,
                                            size_t from_layer,
                                            size_t layers_count);

private:
    /**
     * @brief Обновляет отображаемое имя по metadata и пути к файлу.
     */
    void UpdateDisplayName();

    std::unique_ptr<VHGGUF> m_gguf;
    std::string m_filePath;
    std::string m_displayName;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gguf/vhggufmodel/vhggufmodel.hpp
 * Revision         : 0.2.2
 * Content size     : 6639
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 9d07e4869f50806ac85504a4a8212fe4
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */