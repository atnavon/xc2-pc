#pragma once

#include "ml.h"

#include "AttrTransform.h"
#include "SceneObj.h"
#include "ThreadValue.h"

MM_NAMESPACE(ml)

enum SceneObjLightFlag : uint8
{
	SceneObjLightFlag_Disp,
	SceneObjLightFlag_OffsetMatrix,
	SceneObjLightFlag_COUNT,
};

MM_ENUM_BITMAP(SceneObjLightFlag, SceneObjLightFlags);

struct SceneObjLightRenderInfo
{
	ml::AttrTransform Transform;
};

class SceneObjLight : public ml::SceneObj
{
public:
	static ml::SceneObjLight* Create(ml::Scene* InScene, const void* InData, uint8 InViewIndex);

	explicit SceneObjLight(ml::Scene* InScene, const void* InData, uint8 InViewIndex);
	virtual ~SceneObjLight() override;
	virtual void Update() override;
	void SetDisp(bool bInEnable);
	void SetOffsetMatrix(bool bInEnable);
	void SetPosition(const mm::Vec3& InPosition);
	void SetRotation(const mm::Vec3& InRotation);
	void SetScale(const mm::Vec3& InScale);
	bool IsDisp() const;
	bool IsOffsetMatrix() const;
	bool IsEnv() const;

private:
	ml::DrEnvLightPack* LightPack = nullptr;
	ml::SceneObjLightFlags Flags;
	ThreadValue<ml::SceneObjLightRenderInfo> RenderInfos;
};

MM_NAMESPACE_END()
