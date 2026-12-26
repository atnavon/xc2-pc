#pragma once

#include "gmk.h"

#include "gf/GfGimmickCamera.h"

#include "mm/Function.h"
#include "mm/InlineString.h"

MM_NAMESPACE(gmk)

enum CameraPartyDisp : uint8
{
	CameraPartyDisp_None,
	CameraPartyDisp_Hide,
	CameraPartyDisp_HideExceptPc,
};

struct CameraParams
{
	mm::Str256 Name;
	bool bAutoPlay = true;
	bool bGameSequence = false;
	bool bLocal = false;
	gmk::CameraPartyDisp PartyDisp = {};
	mm::Vec3 Position = mm::Vec3::Zero;
	float Rotation = 0.0f;
};

class Camera
{
public:
	Camera();
	~Camera();
	void Create(const gmk::CameraParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void Play();
	void ApplyPartyDisp(bool bInDisp);
	void SeqWaitLoad(float InDeltaTime);
	void SeqWaitEnd(float InDeltaTime);
	void SeqWaitPlay(float InDeltaTime);
	bool IsValid() const;
	bool IsLoaded() const;
	bool IsEnd() const;

private:
	gmk::CameraParams Params;
	mm::Ref<GfGimmickCamera> GameCamera;
	mm::MemberFunction<void(gmk::Camera::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
