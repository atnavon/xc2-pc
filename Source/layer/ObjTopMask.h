#pragma once

#include "layer.h"

#include "Obj.h"

#include "grlib/Buffer2.h"

MM_NAMESPACE(layer)

class ObjTopMask : public layer::Obj
{
public:
	explicit ObjTopMask(const void* InBinData);
	virtual ~ObjTopMask() override;
	virtual void InitResources() override;
	virtual void UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor) override;
	void Initialize();
	void SetIconIndex(uint16 InIndex);
	uint16 GetIconIndex() const;
	uint16 GetIconCount() const;
	grlib::Buffer2* GetUniformBlock();
	grlib::Texture* GetTexture() const;
	const mm::Recti16& GetViewportRect() const;

private:
	const layer::bin::Def* BinDefData = nullptr;
	layer::TextureData* TextureData = nullptr;
	layer::View* View = nullptr;
	uint16 IconCount = 0;
	uint16 IconIndex = 0;
	mm::Recti16 ViewportRect = mm::Recti16::Zero;
	grlib::Buffer2 MaskUniformBlock;
};

MM_NAMESPACE_END()
