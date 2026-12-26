#pragma once

#include "grlib.h"

#include "Texture.h"

MM_NAMESPACE(grlib)

class DepthStencilTarget : public grlib::Texture
{
public:
	virtual ~DepthStencilTarget() override;
	void InitializeDepthStencil(uint16 InWidth, uint16 InHeight, grlib::Format InFormat, bool bInStencilView, grlib::TextureUsageFlags InUsageFlags);
	void FinalizeDepthStencil();
	void BindDepthStencilTarget() const;
	void ClearDepthStencil(float InDepth, uint8 InStencil);
	void BarrierRead();
	grlib::Texture* GetStencilViewTexture();

private:
	grlib::Texture StencilViewTexture;
	bool bStencilView = false;
};

MM_NAMESPACE_END()
