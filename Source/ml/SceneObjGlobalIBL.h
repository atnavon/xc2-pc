#pragma once

#include "ml.h"

#include "SceneObj.h"

MM_NAMESPACE(ml)

enum SceneObjGlobalIBLFlag : uint8
{
	SceneObjGlobalIBLFlag_Disp,
	SceneObjGlobalIBLFlag_COUNT,
};

MM_ENUM_BITMAP(SceneObjGlobalIBLFlag, SceneObjGlobalIBLFlags);

class SceneObjGlobalIBL : public ml::SceneObj
{
public:
	static ml::SceneObjGlobalIBL* Create(ml::Scene* InScene, const void* InData, uint8 InViewIndex);

	explicit SceneObjGlobalIBL(ml::Scene* InScene, const void* InData, uint8 InViewIndex);
	virtual ~SceneObjGlobalIBL() override;
	virtual void Update() override;
	void SetDisp(bool bInEnable);
	bool IsDisp() const;

private:
	ml::DrGlobalIBLPack* GlobalIBLPack = nullptr;
	ml::SceneObjGlobalIBLFlags Flags;
};

MM_NAMESPACE_END()
