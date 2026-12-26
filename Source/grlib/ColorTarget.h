#pragma once

#include "grlib.h"

#include "Texture.h"

MM_NAMESPACE(grlib)

class ColorTarget : public grlib::Texture
{
public:
	void InitializeColorTarget(uint16 InWidth, uint16 InHeight, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags);
	void InitializeColorTargetArray(uint16 InWidth, uint16 InHeight, uint16 InLayerCount, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags);
	void InitializeColorTargetVolume(uint16 InWidth, uint16 InHeight, uint16 InDepth, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags);
	void InitializeColorTargetCube(uint16 InWidth, uint16 InHeight, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags);
	void InitializeColorTargetCubeArray(uint16 InWidth, uint16 InHeight, uint16 InLayerCount, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags);
	void ClearColor(const float* InColor);
	void ClearColorInt(const uint32* InColor);
	void BindColorTarget() const;
	void BindColorTarget(uint32 InLevel) const;
	void BindColorTargetLayer(uint32 InLayer);
	void BindColorTargetLayer(uint32 InLayer, uint32 InLevel);
	void BarrierRead();
};

MM_NAMESPACE_END()
