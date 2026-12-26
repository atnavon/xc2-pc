#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum SceneObjType : uint32
{
	SceneObjType_Model,
	SceneObjType_Camera,
	SceneObjType_Light,
	SceneObjType_GlobalIBL,
	SceneObjType_COUNT,
	SceneObjType_INVALID = UINT32_MAX,
};

class SceneObj : public mm::NoCopy
{
public:
	explicit SceneObj(ml::Scene* InScene, ml::SceneObjType InType);
	virtual ~SceneObj();
	virtual void Update();
	virtual void Tail();
	virtual void Release();
	ml::SceneObjType GetType() const;
	bool IsRelease() const;

private:
	ml::Scene* Scene = nullptr;
	ml::SceneObjType Type = ml::SceneObjType_INVALID;
	bool bRelease = false;
};

MM_NAMESPACE_END()
