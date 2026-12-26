#pragma once

#include "anm.h"

#include "Animation.h"

#include "mm/InlineString.h"
#include "mm/Vector.h"

MM_NAMESPACE(anm)

class MirrorAnimation : public anm::Animation
{
public:
	explicit MirrorAnimation(const anm::Binding* InSourceBinding, const anm::MirrorMapper* InMapper, mm::MemHandle InMemHandle);
	virtual ~MirrorAnimation() override;
	virtual void SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const override;
	virtual bool GetExtractMotion(float InTime, anm::Transform& OutTransform) const override;
	virtual bool GetDeltaExtractMotion(float InTime, float InDuration, bool bInLoop, anm::Transform& OutTransform) const override;
	anm::Binding* CreateBinding();
	const anm::Binding* GetSourceBinding() const;
	const anm::MirrorMapper* GetMapper() const;

private:
	const anm::Binding* SourceBinding = nullptr;
	const anm::MirrorMapper* Mapper = nullptr;
	mm::Str64 NameStorage;
	void* WorkBuffer = nullptr;
	mutable mm::Vector<anm::Transform> SourceTransforms;
};

MM_NAMESPACE_END()
