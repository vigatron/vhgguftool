/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/aiplatform.hpp
 * Content size  : 534
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 9766964f06b3bf12fe2024b6c31fe860
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include "vhplatform.hpp"

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
#include <algorithm>


using u8 = uint8_t;
using u32 = uint32_t;
using u64 = uint64_t;

// GGUF metadata value types.
enum : uint32_t
{
    UINT8 = 0,
    INT8 = 1,
    UINT16 = 2,
    INT16 = 3,
    UINT32 = 4,
    INT32 = 5,
    FLOAT32 = 6,
    BOOL = 7,
    STRING = 8,
    ARRAY = 9,
    UINT64 = 10,
    INT64 = 11,
    FLOAT64 = 12
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/aiplatform.hpp
 * Revision         : 0.2.2
 * Content size     : 534
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 9766964f06b3bf12fe2024b6c31fe860
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */