#pragma once

#include "anm.h"

#include "Animation.h"

MM_NAMESPACE(anm)

class ReferencePoseAnimation : public anm::Animation
{
public:
	explicit ReferencePoseAnimation(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle);
	virtual ~ReferencePoseAnimation() override;
	virtual void SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const override;
	anm::Binding* CreateBinding();

private:
	const anm::Skeleton* Skeleton = nullptr;
};

MM_NAMESPACE_END()
