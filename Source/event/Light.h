#pragma once

#include "event.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

class Light : public mm::NoCopy
{
public:
	explicit Light(uint32 InViewIndex);
	~Light();
	void Update(const event::FrameInfo& InFrameInfo);
	void Clear();
	void Play(const char* InPath, float InLife);
	void SetPosition(const mm::Vec3& InPosition);
	void SetRotation(const mm::Vec3& InRotation);
	const mm::Vec3& GetPosition() const;
	const mm::Vec3& GetRotation() const;

private:
	const void* BinData = nullptr;
	ml::SceneObjLight* SceneObj = nullptr;
	uint32 ViewIndex = 0;
	float Life = 0.0f;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
