#pragma once

#include "anm.h"

#include "Animation.h"

#include "mm/InlineString.h"

MM_NAMESPACE(anm)

class RetargetAnimation : public anm::Animation
{
public:
	explicit RetargetAnimation(const anm::Binding* InSourceBinding, const anm::RetargetMapper* InMapper, mm::MemHandle InMemHandle);
	virtual ~RetargetAnimation() override;
	virtual void SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const override;
	virtual bool GetExtractMotion(float InTime, anm::Transform& OutTransform) const override;
	virtual bool GetDeltaExtractMotion(float InTime, float InDuration, bool bInLoop, anm::Transform& OutTransform) const override;
	anm::Binding* CreateBinding();
	const anm::Binding* GetSourceBinding() const;

private:
	const anm::Binding* SourceBinding = nullptr;
	const anm::RetargetMapper* Mapper = nullptr;
	void* WorkBuffer = nullptr;
	mm::Str64 NameStorage;
};

MM_NAMESPACE_END()
