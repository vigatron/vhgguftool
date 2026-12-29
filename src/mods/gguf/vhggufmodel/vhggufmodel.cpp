/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gguf/vhggufmodel/vhggufmodel.cpp
 * Content size  : 7889
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 61846bfe5d5a06b0260e2510aea5c9fc
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file vhggufmodel.cpp
 * @brief Реализация доменной модели загруженного GGUF-файла.
 */

#include "vhggufmodel.hpp"

#include "gguf/vhgguf.hpp"
#include "gguf/vhggufmetainfo.hpp"
#include "gguf/vhgguftensor.hpp"
#include "mods/scan/scan.hpp"

#include <exception>

namespace {

/**
 * @brief Выделяет имя файла из пути без использования платформенных API.
 * @param fileName Полный путь или имя файла.
 * @return Имя файла без каталога.
 */
std::string FileNameOnly(const std::string &fileName)
{
    const std::size_t pos = fileName.find_last_of("/\\");
    if (pos == std::string::npos)
        return fileName;
    return fileName.substr(pos + 1);
}

} // namespace

/**
 * @brief Создаёт пустую незагруженную модель.
 */
VHGGUFModel::VHGGUFModel() = default;

/**
 * @brief Деструктор.
 */
VHGGUFModel::~VHGGUFModel() = default;

/**
 * @brief Загружает GGUF-файл по пути.
 * @details Сканирует файл во временный VHGGUF. При успехе текущая модель
 *          атомарно заменяется новой; при ошибке прежняя модель остаётся
 *          без изменений.
 * @param fileName Путь к .gguf файлу.
 * @return `vok` при успехе, код ошибки иначе.
 */
verr VHGGUFModel::Load(const std::string &fileName)
{
    if (fileName.empty())
        return verrmsg(1, "Model file path is empty");

    try {
        VHGGUF tmp;
        const verr scanResult = Scan_GGUF_File(tmp, fileName);
        if (scanResult != vok)
            return scanResult;

        Adopt(std::move(tmp), fileName);
        return vok;
    } catch (const std::exception &e) {
        return verrmsg(2, std::string("GGUF load failed: ") + e.what());
    }
}

/**
 * @brief Принимает уже просканированный VHGGUF во владение.
 * @details Используется, когда файл уже был открыт внешним конвейером
 *          (например, CLI-командами). Обновляет путь и отображаемое имя.
 * @param gguf Просканированный GGUF-reader.
 * @param fileName Путь к файлу модели.
 */
void VHGGUFModel::Adopt(VHGGUF &&gguf, const std::string &fileName)
{
    m_gguf = std::make_unique<VHGGUF>(std::move(gguf));
    m_filePath = fileName;
    UpdateDisplayName();
}

/**
 * @brief Проверяет, загружена ли модель.
 * @return `true`, если модель загружена.
 */
bool VHGGUFModel::is_loaded() const
{
    return m_gguf != nullptr;
}

/**
 * @brief Возвращает путь к файлу модели.
 * @return Путь, переданный при загрузке.
 */
const std::string &VHGGUFModel::file_path() const
{
    return m_filePath;
}

/**
 * @brief Возвращает отображаемое имя модели.
 * @return Имя из `general.name` или имя файла модели.
 */
const std::string &VHGGUFModel::display_name() const
{
    return m_displayName;
}

/**
 * @brief Возвращает количество записей metadata.
 */
u64 VHGGUFModel::get_metadata_count() const
{
    return m_gguf ? m_gguf->get_metadata_count() : 0;
}

/**
 * @brief Возвращает количество тензоров.
 */
u64 VHGGUFModel::get_tensor_count() const
{
    return m_gguf ? m_gguf->get_tensor_count() : 0;
}

/**
 * @brief Возвращает абсолютное смещение начала секции данных.
 */
u64 VHGGUFModel::get_data_start() const
{
    return m_gguf ? m_gguf->get_data_start() : 0;
}

/**
 * @brief Возвращает metadata-запись по индексу.
 * @param idx Индекс записи.
 * @return Константная ссылка на запись.
 */
const VHGUFFMetaInfo &VHGGUFModel::GetMeta(std::size_t idx) const
{
    return m_gguf->GetMeta(idx);
}

/**
 * @brief Возвращает дескриптор тензора по индексу.
 * @param idx Индекс тензора.
 * @return Константная ссылка на дескриптор.
 */
const VHGUFFTensor &VHGGUFModel::GetTensor(std::size_t idx) const
{
    return m_gguf->GetTensor(idx);
}

/**
 * @brief Ищет metadata-запись по ключу.
 * @param key Ключ metadata.
 * @param presult Выходной индекс записи.
 * @return `true`, если запись найдена.
 */
bool VHGGUFModel::FindMetaID(const std::string &key, size_t *presult) const
{
    return m_gguf ? m_gguf->FindMetaID(key, presult) : false;
}

/**
 * @brief Ищет тензор по имени.
 * @param keydesc Имя тензора.
 * @param presult Выходной индекс тензора.
 * @return `true`, если тензор найден.
 */
bool VHGGUFModel::FindTensorID(const std::string &keydesc, size_t *presult) const
{
    return m_gguf ? m_gguf->FindTensorID(keydesc, presult) : false;
}

/**
 * @brief Читает сырые байты значения metadata.
 * @param idx Индекс metadata-записи.
 * @param out Выходной буфер.
 * @return `true` при успехе.
 */
bool VHGGUFModel::ReadMetaData(std::size_t idx, std::vector<uint8_t> &out)
{
    if (!m_gguf || idx >= m_gguf->get_metadata_count())
        return false;
    return m_gguf->ReadMetaData(idx, out);
}

/**
 * @brief Читает сырые байты тензора по индексу.
 * @param tensorIndex Индекс тензора в модели.
 * @param from_layer Начальный слой (строка).
 * @param layers_count Количество слоёв (0 — все оставшиеся).
 * @return Прочитанные байты; пустой вектор при ошибке.
 */
std::vector<uint8_t> VHGGUFModel::ReadTensorBytes(std::size_t tensorIndex,
                                                   size_t from_layer,
                                                   size_t layers_count)
{
    if (!m_gguf || tensorIndex >= m_gguf->get_tensor_count())
        return {};
    return m_gguf->ReadTensorBytes(m_gguf->GetTensor(tensorIndex),
                                   from_layer, layers_count);
}

/**
 * @brief Читает содержимое 16-битного тензора как BF16/F16-значения.
 * @param tensorIndex Индекс тензора в модели.
 * @param from_layer Начальный слой (строка).
 * @param layers_count Количество слоёв (0 — все оставшиеся).
 * @return Прочитанные значения; пустой вектор при ошибке.
 */
std::vector<uint16_t> VHGGUFModel::ReadTensorContent(std::size_t tensorIndex,
                                                      size_t from_layer,
                                                      size_t layers_count)
{
    if (!m_gguf || tensorIndex >= m_gguf->get_tensor_count())
        return {};
    return m_gguf->ReadTensorContent(m_gguf->GetTensor(tensorIndex),
                                     from_layer, layers_count);
}

/**
 * @brief Обновляет отображаемое имя по metadata и пути к файлу.
 */
void VHGGUFModel::UpdateDisplayName()
{
    m_displayName = FileNameOnly(m_filePath);

    if (!m_gguf)
        return;

    std::size_t metaIndex = 0;
    if (!m_gguf->FindMetaID("general.name", &metaIndex))
        return;

    const VHGUFFMetaInfo &meta = m_gguf->GetMeta(metaIndex);
    if (meta.type() != STRING)
        return;

    const std::string &name = meta.value_str();
    if (!name.empty())
        m_displayName = name;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gguf/vhggufmodel/vhggufmodel.cpp
 * Revision         : 0.2.2
 * Content size     : 7889
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 61846bfe5d5a06b0260e2510aea5c9fc
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */