/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/texttools/texttools.cpp
 * Content size  : 1424
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : b506c178eee6fe6bf7509ce59931a99e
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "texttools.hpp"

#include "vhplatform.hpp"

#include <fstream>
#include <iostream>
#include <iomanip>


/** @brief Convert a value to a hexadecimal string. @param val Value to convert. @return Hexadecimal string. */
std::string addrhex(uint64_t val) {
    std::stringstream ss;
    ss << std::hex << val;
    std::string hex_str = ss.str();
    return hex_str;
}

/** @brief Dump a BF16 value. @param v BF16 value. */
void dump_bf16(uint16_t v)
{
    bool sign = (v >>15)& 1;
    uint8_t exp = (v & 0x7FFF) >> 7;
    uint8_t mnt =  v & 127;

    printf("%.4x  %c%.3d.%.3d \n", v, sign ? '-': ' ', exp, mnt);

}

/**
 * @brief Format a size in bytes as a compact "smart" string.
 * @details Uses binary units (1024-based). Values below 1 KiB are printed as
 *          plain bytes; larger values use K/M/G/T with the remainder truncated.
 *          Examples: 368 -> "368", 1024 -> "1K", 1048600 -> "1M".
 * @param val Size in bytes.
 * @return Human-readable size string.
 */
std::string smartsize(size_t val)
{
    const size_t k = F1K;
    const size_t m = F1M;
    const size_t g = F1K * F1M;
    const size_t t = F1M * F1M;

    if (val < k)
        return std::to_string(val);
    if (val < m)
        return std::to_string(val / k) + "K";
    if (val < g)
        return std::to_string(val / m) + "M";
    if (val < t)
        return std::to_string(val / g) + "G";

    return std::to_string(val / t) + "T";
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/texttools/texttools.cpp
 * Revision         : 0.2.2
 * Content size     : 1424
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : b506c178eee6fe6bf7509ce59931a99e
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */