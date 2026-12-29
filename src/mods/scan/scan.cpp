/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/scan/scan.cpp
 * Content size  : 1396
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : bfcba7011362476b2e55b68322427d45
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "scan.hpp"

/**
 * @brief Open and fully parse the GGUF model structure.
 * @details Opens the model file and runs the full scan pipeline:
 *          header, metadata, tensors and calibration. Every stage must
 *          succeed, otherwise the first failing stage's error code is returned.
 * @param gguf GGUF reader instance to populate.
 * @param args Parsed CLI arguments (provides the model file path).
 * @return `vok` on success, error code otherwise.
 */
verr Scan_GGUF_File(VHGGUF & gguf, const std::string &modelFileName)
{

    if (vok != gguf.open(modelFileName))
        return verrmsg(1, "Invalid Model file " + modelFileName);

    if (vok != gguf.ProcessHeader())
        return verrmsg(2, "Invalid GGUF Header File");

    if (vok != gguf.ProcessMetadata())
        return verrmsg(3, "ProcessMetadata failed");

    if (vok != gguf.ProcessTensors())
        return verrmsg(4, "ProcessTensors failed");

    if (vok != gguf.Calibrate())
        return verrmsg(5, "Calibration failed");

    return vok;
}

/**
 * @brief Open and fully parse the GGUF model structure from CLI arguments.
 * @param gguf GGUF reader instance to populate.
 * @param args Parsed CLI arguments (provides the model file path).
 * @return `vok` on success, error code otherwise.
 */
verr Scan_GGUF_File(VHGGUF & gguf, const CLIArgs &args)
{
    return Scan_GGUF_File(gguf, args.modelFileName);
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/scan/scan.cpp
 * Revision         : 0.2.2
 * Content size     : 1396
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : bfcba7011362476b2e55b68322427d45
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */