/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/cliparams.hpp
 * Content size  : 1236
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 2b8fdf775724f42fc88c19f1885c6195
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include <cstddef>

#include "vhplatform.hpp"

// Структура для удобной передачи аргументов в логику приложения
struct CLIArgs
{
    CLIArgs() { }

    bool PartialTensorExtraction() const {
        return param_tensor_only_s || param_tensor_only_e || param_tensor_only_m;
    }

    //
    std::string modelFileName;

    //
    std::string cmd;

    bool showInfo = false;
    bool showMeta = false;
    bool showTensors = false;
    bool showAll = false;

    bool cmdGUI = false;
    bool cmdExtractMeta = false;
    bool cmdExtractTensor = false;
    bool cmdVersion = false;

    // Extract *Meta* Info
    std::string meta_key;  // Key MetaInfo для извлечения

    // Файл сохранения MetaInfo
    std::string saveMetaFile;

    // Extract *Tensor* Data
    std::string tensor_name;  // Имя Tensor для извлечения
    size_t tensor_layer_from;   // Starting Layer
    size_t tensor_layer_count;  // Layers Count (0 = all)

    bool param_tensor_only_s = false;
    bool param_tensor_only_e = false;
    bool param_tensor_only_m = false;

    // Файл сохранения TensorData
    std::string saveTensorFile;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/cliparams.hpp
 * Revision         : 0.2.2
 * Content size     : 1236
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 2b8fdf775724f42fc88c19f1885c6195
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */