#pragma once

#include "gf.h"

#include "GfComAnimation.h"
#include "GfPackAnimMot.h"

#include "arc/Data.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

struct GfComPackAnimParams
{
	const char* StartAnimName = nullptr;
	bool bLocalSpace = false;
	mm::InlineVector<const void*, 8> AnimDatas;
};

class GfComPackAnim : public GfComAnimation
{
public:
	MM_RTTI_CHILD(GfComPackAnim, GfComAnimation);

	GfComPackAnim();
	virtual ~GfComPackAnim() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex) override;
	virtual void Cleanup() override;
	void Setup(const GfComPackAnimParams& InParams);
	void Play(const char* InAnimName);
	void Play(const void* InAnimData);
	void Stop();
	void SetSpeed(float InSpeed);
	bool IsPlayEnd() const;

private:
	bool bLocalSpace = true;
	GfPackAnimMot MotControl;
	mm::InlineVector<arc::ArcData*, 8> AnimArchives;
};

MM_NAMESPACE_END()
