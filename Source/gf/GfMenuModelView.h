#pragma once

#include "gf.h"

#include "fw/Camera.h"

#include "mm/InlineArray.h"
#include "mm/InlineVector.h"
#include "mm/Vector.h"

#include "ui/ControlSimple.h"

MM_NAMESPACE(gf)

enum GfMenuModelViewControlChannel : uint32
{
	GfMenuModelViewControlChannel_PositionX,
	GfMenuModelViewControlChannel_PositionY,
	GfMenuModelViewControlChannel_PositionZ,
	GfMenuModelViewControlChannel_ScaleX,
	GfMenuModelViewControlChannel_ScaleY,
	GfMenuModelViewControlChannel_ScaleZ,
	GfMenuModelViewControlChannel_Alpha,
	GfMenuModelViewControlChannel_Rotation,
	GfMenuModelViewControlChannel_VanishRatio,
	GfMenuModelViewControlChannel_COUNT,
};

struct GfMenuModelViewObj
{
	GfObjHandle ObjHandle;
	ui::ControlSimple<GfMenuModelViewControlChannel_COUNT> Control;
};

struct GfMenuModelViewEffect
{
	fw::EffectHandle EffectHandle;
	GfObjHandle ObjHandle;
};

class GfMenuModelView : public mm::NoCopy
{
public:
	static fw::Transform& GetTransform(GfObjHandle InObjHandle);
	static fw::Transform& GetTransformLocal(GfObjHandle InObjHandle);
	static bool GetEffectPoint(GfObjHandle InObjHandle, const char* InName, mm::Vec3& OutPoint);

	explicit GfMenuModelView(ui::ObjHandle InObjHandle, uint32 InId);
	~GfMenuModelView();
	void Update();
	GfObjHandle AddDriver(uint32 InDriverId, const fw::Transform& InTransform, const char* InModelResource = nullptr, bool bInFadeIn = false);
	GfObjHandle AddBlade(uint32 InBladeId, const fw::Transform& InTransform, const char* InModelResource = nullptr, bool bInFadeIn = true);
	void SendObjCommand(GfObjHandle InObjHandle, const char* InCommand);
	void DeleteObj(GfObjType InObjType, uint32 InObjId);
	void DeleteObj(GfObjHandle InObjHandle);
	void AttachObj(GfObjHandle InObjHandle, GfObjHandle InAttachObjHandle, const char* InBoneName);
	void SetObjDisp(GfObjHandle InGfObjHandle, bool bInEnable);
	void SetObjScale(GfObjHandle InGfObjHandle, const mm::Vec3& InScale);
	void SetObjVanishParams(GfObjHandle InGfObjHandle, uint32 InId);
	void SetObjVanishRatio(GfObjHandle InGfObjHandle, float InRatio);
	GfObjHandle FindObj(GfObjType InObjType, uint32 InObjId) const;
	GfObjHandle FindMapObj(uint32 InIndex) const;
	bool CheckObj(GfObjType InObjType, uint32 InObjId) const;
	const char* GetObjAnimState(GfObjHandle InObjHandle) const;
	void StartObjControl(const GfMenuModelViewControlParams& InParams);
	bool IsObjControlBusy(GfObjHandle InObjHandle) const;
	void AddMapObj(uint32 InIndex);
	uint32 GetMapObjId(uint32 InIndex) const;
	void PlayEffect(uint32 InIndex, const char* InName, GfObjHandle InObjHandle);
	void PlayEffectCaster(uint32 InIndex, const char* InName, GfObjHandle InObjHandle);
	void StopEffect(uint32 InIndex);
	void RemoveEffect(uint32 InIndex);
	uint32 AddCamera(fw::Camera* InCamera);
	void ResetCamera(uint32 InIndex, float InBlendTime);
	void PushCamera(uint32 InIndex, float InBlendTime);
	void PopCamera(float InBlendTime);
	void SetCameraPos(uint32 InIndex, const mm::Vec3& InPosition);
	void SetCameraYaw(uint32 InIndex, float InYaw);
	void PlayCameraMotion(const char* InName, const mm::Vec3& InPosition, float InRotation);
	void StopCameraMotion();
	const mm::Vec3& GetCameraPos(uint32 InIndex) const;
	const mm::Vec3& GetCameraRot(uint32 InIndex) const;
	GfMenuModelViewObj* GetObjInfo(GfObjHandle InObjHandle);
	const GfMenuModelViewObj* GetObjInfo(GfObjHandle InObjHandle) const;
	bool IsLoading() const;

private:
	bool bResourceLoaded = false;
	uint32 Id = 0;
	uint32 ViewIndex = 0;
	mm::InlineVector<GfMenuModelViewObj, 16> ObjInfos;
	mm::InlineArray<GfMenuModelViewEffect, 16> EffectInfos;
	mm::Vector<mm::Ref<fw::Camera>> Cameras;
	mm::InlineVector<uint32, 16> CameraStack;
	mm::Ref<GfGimmickCamera> MotionCamera;
	mm::Ref<fw::EffectPack> EffectPack;
	mm::Ref<fw::CommonResource> CameraResource;
	mm::Ref<fw::CommonResource> EffectResource;
};

struct GfMenuModelViewControlParams
{
	GfMenuModelViewControlParams(GfObjHandle InObjHandle, float InDuration, bool bInLoop);
	void SetAddPosX(float InAdd);
	void SetAddPosY(float InAdd);
	void SetAddPosZ(float InAdd);
	void SetMovePosX(float InTo);
	void SetMovePosX(float InFrom, float InTo);
	void SetMovePosY(float InTo);
	void SetMovePosY(float InFrom, float InTo);
	void SetMovePosZ(float InTo);
	void SetMovePosZ(float InFrom, float InTo);
	void SetMoveRot(float InTo);
	void SetMoveScaleX(float InTo);
	void SetMoveScaleX(float InFrom, float InTo);
	void SetMoveScaleY(float InTo);
	void SetMoveScaleY(float InFrom, float InTo);
	void SetMoveScaleZ(float InTo);
	void SetMoveScaleZ(float InFrom, float InTo);
	void SetMoveAlpha(float InTo);
	void SetMoveVanish(float InTo);

	GfObjHandle ObjHandle;
	ui::CurveType CurveType = ui::CurveType_Linear;
	bool bLoop = false;
	float Duration = 0.0f;
	float Values[GfMenuModelViewControlChannel_COUNT] = {};
};

MM_NAMESPACE_END()
