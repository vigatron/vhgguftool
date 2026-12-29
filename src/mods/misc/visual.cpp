/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/misc/visual.cpp
 * Content size  : 1322
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 306aecc5d1b78b820df341e0cf8b268b
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "visual.hpp"

/** @brief Print a 2D bit field. @param arr Bit array. @param w Width. */
void ShowBitField2D(const std::vector<uint8_t> &arr, size_t w, bool boolean)
{

    printf("show() w=%d", (uint16_t)w);

    for (size_t idx = 0; idx < arr.size() * 8; idx++)
    {

        if (!(idx % w))
            printf("\n");
            
        if(boolean)
            if( (idx % 8) != 7)
                continue;

        bool val = VHBits::BitVal(arr.data(), idx);
        printf("%c", val ? 'X' : '.');
    }

    printf("\n\n");
}


/** @brief Extract sign bits of a tensor. @param gguf GGUF reader. @param tensorname Tensor name. @param layer Layer index. @return Sign bit array. */
std::vector<uint8_t> ExtractTensorsSigns(
    VHGGUF &gguf,
    const std::string &tensorname,
    std::size_t layer)
{
    std::vector<uint8_t> r;

    size_t tidx;

    // Valid key ?
    if (!gguf.FindTensorID(tensorname, &tidx))
        return r;

    const VHGUFFTensor &tensor = gguf.GetTensor(tidx);

    //
    std::vector<uint16_t> arrbf16 = gguf.ReadTensorContent(tensor, layer, 1);

    //
    r.resize(static_cast<std::size_t>(arrbf16.size() / 8), 0);

    for (size_t idx = 0; idx < arrbf16.size(); idx++)
    {
        if ((arrbf16[idx] >> 15) & 1)
            VHBits::BitSet(r.data(), idx);
    }

    return r;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/misc/visual.cpp
 * Revision         : 0.2.2
 * Content size     : 1322
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 306aecc5d1b78b820df341e0cf8b268b
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */