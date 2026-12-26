#pragma once

#include "gf.h"

#include "GfFieldPartEffect.h"
#include "GfFieldPartsColiUserData.h"

#include "mm/Vector.h"

MM_NAMESPACE(gf)

struct GfFieldPartAnimInfo
{
	GfFieldPartsColiAnim* Owner = nullptr;
	uint16 LodId = 0;
	int32 ModelPartIndex = NO_INDEX;
	int32 CollisionPartIndex = NO_INDEX;
	bool bPlay = false;
	bool bReverse = false;
	bool bDisp = true;
	float Speed = 1.0f;
	bool bFadeInCollision = false;
	bool bFadeOutCollision = false;
	float FadeDuration = -1.0f;
	float FadeElapsed = 0.0f;
	float PopDistanceSqr = 2500.0f;
	GfObjHandle ObjHandle;
	GfFieldPartEffect Effect;
	GfFieldPartsColiUserData ColiUserData;
};

class GfFieldPartsColiAnim : public mm::NoCopy
{
public:
	GfFieldPartsColiAnim();
	~GfFieldPartsColiAnim();
	void Create(ml::SceneObjModel* InMapSceneObj, idcoli::Obj* InIDColuObj);
	void Dispose();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void CreatePartInfos();
	void DisposePartInfos();
	void InitializeEffects();
	void ClearEffects();
	void UpdatePart(GfFieldPartAnimInfo& InPartInfo, const fw::UpdateInfo& InUpdateInfo);
	void UpdatePartAnim(GfFieldPartAnimInfo& InPartInfo, ml::SceneAccSeamPart& InPartAcc, float InDeltaFrame);
	void UpdatePartFade(GfFieldPartAnimInfo& InPartInfo, ml::SceneAccSeamPart& InPartAcc, float InDeltaTime);
	void UpdatePartPopDepopEffects(GfFieldPartAnimInfo& InPartInfo, ml::SceneAccSeamPart& InPartAcc);
	void UpdatePartEffect(GfFieldPartAnimInfo& InPartInfo, ml::SceneAccSeamPart& InPartAcc);
	void UpdatePartCollision(GfFieldPartAnimInfo& InPartInfo, ml::SceneAccSeamPart& InPartAcc);
	void SyncTransformComponent(GfFieldPartAnimInfo& InPartInfo, const mm::Mat44& InMatrix);
	void SetDisp(uint16 InLodId, bool bInEnable, float InFadeDuration);
	void SetPlaySpeed(uint16 InLodId, float InSpeed);
	bool Play(uint16 InLodId, bool bInReverse, bool bInReset);
	void Stop(uint16 InLodId);
	bool IsValid() const;
	bool IsIdExist(uint16 InLodId) const;
	bool IsPlayEnd(uint16 InLodId) const;
	bool IsPlayLoop(uint16 InLodId) const;
	float GetPlayDuration(uint16 InLodId) const;
	ml::SceneObjModel* GetMapSceneObj() const;

private:
	ml::SceneObjModel* MapSceneObj = nullptr;
	idcoli::ObjGrand* IDColiObj = nullptr;
	mm::Vector<GfFieldPartAnimInfo> PartInfos;
};

MM_NAMESPACE_END()
