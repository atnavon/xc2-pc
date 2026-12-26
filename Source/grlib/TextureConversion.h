#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)

uint32 TextureGetLinearSize(uint32 InWidth, uint32 InHeight, uint32 InDepth, uint32 InLevelCount, uint32 InLayerCount, grlib::Format InFormat);
void TextureBlockLinearToLinear(void* InBuffer, const void* InData, uint32 InWidth, uint32 InHeight, uint32 InDepth, uint32 InLevelCount, uint32 InLayerCount, grlib::Format InFormat);

MM_NAMESPACE_END()
