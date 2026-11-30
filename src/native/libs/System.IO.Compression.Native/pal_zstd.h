// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.

#pragma once

#include <stddef.h>
#include <stdint.h>
#include "pal_compiler.h"

PALEXPORT size_t CompressionNative_ZstdTrainDictionary(void* dictionary,
                                                       size_t dictionaryCapacity,
                                                       const void* samples,
                                                       const size_t* sampleSizes,
                                                       uint32_t sampleCount,
                                                       int32_t quality);
