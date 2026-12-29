/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/cmds/cmd_run_commands.cpp
 * Content size  : 2918
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 89f6393f6078b0f7fc737cb7168f7cd5
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "cmd_run_commands.hpp"

#include "mods/misc/visual.hpp"

#include "vhfsys.hpp"

/**
 * @brief Execute application logic.
 * @param args Parsed CLI arguments.
 * @return Result code.
 * */
verr RunCommand(VHGGUF & gguf, const CLIArgs &args)
{

    // cmd Show GGUF Info
    if(args.showInfo)
        gguf.dump_gguf_info();

    // cmd Show MetaInfo ?
    if(args.showMeta)
        gguf.dump_metainfo();

    // cmd Show Tensors ?
    if(args.showTensors)
        gguf.dump_tensors();

    // Command: Extract Meta Info
    if(args.cmdExtractMeta) {

        size_t midx;
        if (!gguf.FindMetaID(args.meta_key, &midx))
            return verrmsg(1, "Meta info not found: " + args.meta_key);

        std::vector<uint8_t> data;
        if (!gguf.ReadMetaData(midx, data))
            return verrmsg(2, "Cant extract meta info");

        // Save Result
        VHFile outfile(args.saveMetaFile);
        if (!outfile.write(reinterpret_cast<const uint8_t*>(data.data()), data.size()))
            return verrmsg(2, "Cant save meta info to file: " + args.saveMetaFile);

        return vok;
    }

    // Command: Extract tensor data array
    if(args.cmdExtractTensor) {

        size_t tidx;
        if (!gguf.FindTensorID(args.tensor_name, &tidx))
            return verrmsg(1, "Tensor data not found: " + args.tensor_name);

        //
        const VHGUFFTensor &tensor = gguf.GetTensor(tidx);

        std::vector<uint8_t> arru8;

        if(args.PartialTensorExtraction()) { 

            std::vector<uint16_t> arru16 = gguf.ReadTensorContent(
                tensor,
                args.tensor_layer_from,
                args.tensor_layer_count);

            arru8.resize(arru16.size());

            // Extract fields before saving?
            if(args.param_tensor_only_s) {

                for(size_t i=0;i<arru16.size();i++)
                    arru8[i] = arru16[i]>>15;

                // Misc
                // cmdShowSignsMap(data, 32, 64);
                bool boolarray = true;
                ShowBitField2D(arru8, 512, boolarray);

            } else if(args.param_tensor_only_e) {

                for(size_t i=0;i<arru16.size();i++)
                    arru8[i] = (arru16[i]>>7) & 0xFF;

            } else if(args.param_tensor_only_m) {

                for(size_t i=0;i<arru16.size();i++)
                    arru8[i] = arru16[i] & 0x7F;

            }

        } else {

            arru8 = gguf.ReadTensorBytes(
                tensor,
                args.tensor_layer_from,
                args.tensor_layer_count);

        }


        if(!arru8.size())
            return verrmsg(2, "Cant extract tensor layers");


        // Save Result
        VHFile outfile(args.saveTensorFile);

        if (!outfile.write(arru8.data(), arru8.size()))
            return verrmsg(2, "Cant save tensor data to file: " + args.saveTensorFile);

        return vok;
    }

    return vok;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/cmds/cmd_run_commands.cpp
 * Revision         : 0.2.2
 * Content size     : 2918
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 89f6393f6078b0f7fc737cb7168f7cd5
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */