#pragma once

#include "ml.h"

#include "AttrTransform.h"
#include "SceneObj.h"
#include "ThreadValue.h"

#include "mm/InlineString.h"

MM_NAMESPACE(ml)

enum SceneObjModelFlag : uint8
{
	SceneObjModelFlag_Disp,
	SceneObjModelFlag_Clip,
	SceneObjModelFlag_Map,
	SceneObjModelFlag_Unpaused,
	SceneObjModelFlag_PendingDisp,
	SceneObjModelFlag_COUNT,
};

MM_ENUM_BITMAP(SceneObjModelFlag, SceneObjModelFlags);

struct SceneObjModelRenderInfo
{
	ml::AttrTransform Transform;
};

class SceneObjModel : public ml::SceneObj
{
public:
	static ml::SceneObjModel* Create(ml::Scene* InScene, const void* InData, const char* InPath, uint8 InViewIndex);

	explicit SceneObjModel(ml::Scene* InScene, const void* InData, const char* InPath, uint8 InViewIndex);
	virtual ~SceneObjModel() override;
	virtual void Update() override;
	virtual void Tail() override;
	void SetMatrix(const mm::Mat44& InMatrix);
	void SetPosition(const mm::Vec3& InPosition);
	void AddPosition(const mm::Vec3& InPosition);
	void SetRotation(const mm::Vec3& InRotation);
	void AddRotation(const mm::Vec3& InRotation);
	void SetRotation(const mm::Quat& InRotation);
	void AddRotation(const mm::Quat& InRotation);
	void SetScale(const mm::Vec3& InScale);
	void AddScale(const mm::Vec3& InScale);
	void SetSpeed(float InSpeed);
	void SetDisp(bool bInEnable);
	void SetClip(bool bInEnable);
	void SetAlpha(float InAlpha);
	void SetForceHighResTextures(bool bInEnable);
	ml::DrMdoCtlObj* GetModel();
	const ml::SceneObjModelRenderInfo& GetRenderInfo(bool bInNext = false) const;
	float GetRadius() const;
	float GetAlpha() const;
	bool IsDisp() const;
	bool IsClip() const;
	bool IsMap() const;
	bool IsRender() const;

private:
	ml::DrMdoCtlObj* Model = nullptr;
	ml::DrManager* DrawManager = nullptr;
	ml::SceneObjModelFlags Flags;
	float Speed = 1.0f;
	ml::ThreadValue<ml::SceneObjModelRenderInfo> RenderInfos;
	mm::Str128 StreamingFilePath;
};

MM_NAMESPACE_END()
