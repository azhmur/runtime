// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.

#include "pal_zstd.h"

#if !defined(USE_SYSTEM_ZSTD)
#define ZDICT_STATIC_LINKING_ONLY
#endif
#include <zdict.h>

size_t CompressionNative_ZstdTrainDictionary(void* dictionary,
                                             size_t dictionaryCapacity,
                                             const void* samples,
                                             const size_t* sampleSizes,
                                             uint32_t sampleCount,
                                             int32_t quality)
{
#if defined(USE_SYSTEM_ZSTD)
    // Use the stable API to select dictionary content and tune its entropy tables
    // for the requested quality when linking to a system Zstandard library.
    size_t dictionarySize = ZDICT_trainFromBuffer(dictionary, dictionaryCapacity, samples, sampleSizes, sampleCount);
    if (ZDICT_isError(dictionarySize))
    {
        return dictionarySize;
    }

    size_t headerSize = ZDICT_getDictHeaderSize(dictionary, dictionarySize);
    if (ZDICT_isError(headerSize))
    {
        return headerSize;
    }

    ZDICT_params_t parameters = { 0 };
    parameters.compressionLevel = quality;
    return ZDICT_finalizeDictionary(dictionary,
                                    dictionaryCapacity,
                                    (const char*)dictionary + headerSize,
                                    dictionarySize - headerSize,
                                    samples,
                                    sampleSizes,
                                    sampleCount,
                                    parameters);
#else
    // Use the default trainer's FastCover settings with the requested compression quality.
    ZDICT_fastCover_params_t parameters = { 0 };
    parameters.d = 8;
    parameters.steps = 4;
    parameters.zParams.compressionLevel = quality;
    return ZDICT_optimizeTrainFromBuffer_fastCover(dictionary, dictionaryCapacity, samples, sampleSizes, sampleCount, &parameters);
#endif
}
