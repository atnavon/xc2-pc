#pragma once

#include "layer.h"

MM_NAMESPACE(layer)

class AccDefObj : public mm::NoCopy
{
public:
	explicit AccDefObj(layer::Obj* InObj);
	void SetIconIndex(uint16 InIndex);
	void SetGaugeMode(layer::GaugeMode InMode);
	void SetGaugeValue(float InValue);
	void SetTextureData(const void* InBinData);
	void SetTextureData(grlib::Texture* InTexture);
	uint16 GetIconIndex() const;
	uint16 GetIconCount() const;
	layer::GaugeMode GetGaugeMode() const;
	float GetGaugeValue() const;

private:
	layer::Obj* Obj = nullptr;
};

MM_NAMESPACE_END()
