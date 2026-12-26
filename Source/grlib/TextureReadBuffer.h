#pragma once

#include "grlib.h"

#include "BaseBuffer.h"

MM_NAMESPACE(grlib)

class TextureReadBuffer : public grlib::BaseBuffer
{
public:
	void Initialize(uint32 InSize);
	void Read(grlib::Texture* InTexture, uint32 InOffset, uint32 InLevel);
	void Read(grlib::Texture* InTexture, uint32 InOffset, uint32 InLevel, uint32 InX, uint32 InY, uint32 InZ, uint32 InWidth, uint32 InHeight, uint32 InDepth);
	const void* GetBuffer() const;
	uint32 GetSize();
};

MM_NAMESPACE_END()
