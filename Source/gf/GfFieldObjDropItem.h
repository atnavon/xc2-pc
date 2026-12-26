#pragma once

#include "gf.h"

#include "mm/Vector.h"

MM_NAMESPACE(gf)

struct GfDropItemInfo
{
	uint32 ItemId = 0;
	uint8 PopCount = 0;
	uint8 ItemChance = 0;
	uint32 Gold = 0;
	uint32 EtherCube = 0;
	float ExtraLife = 0.0f;
};

struct GfDropItemEmitParams
{
	mm::Vec3 Position = mm::Vec3::Zero;
	float Rotation = 0.0f;
	float Angle = MM_PI;
	float Distance = 0.0f;
	float InitWaitTime = 0.0f;
	float InitWaitTimeRand = 0.0f;
	mm::Vector<GfDropItemInfo> ItemInfos;
	uint32 RandomItemPopCount = 0;
	uint8 ParamIndex = 0;
	uint8 SalvageResourceId = 0;
};

class GfFieldObjDropItem : public mm::NoCopy
{
public:
	static float EmitDropItems(const GfDropItemEmitParams& InParams);
	static GfObjHandle EmitDropItem(uint8 InParamIndex, uint32 InItemId, float InExtraLife);
	static GfObjHandle EmitDropGold(uint8 InParamIndex, uint32 InGold);
	static GfObjHandle EmitDropEtherCube(uint8 InParamIndex, uint32 InEtherCube);
	static bool ApplyGetItem(GfObjHandle InObjHandle, GfObjHandle InCharaObjHandle);

	explicit GfFieldObjDropItem(GfObjHandle InObjHandle);
	~GfFieldObjDropItem();
	void Initialize();
	void Finalize();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void CreateEffect();
	void DisposeEffect();
	void BindGameObj(GfObjHandle InObjHandle);
	void UnbindGameObj(GfObjHandle InObjHandle);
	void SetEventDisp(bool bInDisp);
	bool CanGetItem(GfObjHandle InCharaObjHandle, float InCollectRadius);
	void ApplyGetItem(GfObjHandle InCharaObjHandle);
	void CreateCollectEffect(GfObjHandle InCharaObjHandle);
	void PlaySe(uint32 InSoundId);
	GfObjHandle GetObjHandle() const;

private:
	GfObjHandle ObjHandle;
	const GfDropItemParam* Param = nullptr;
	uint16 DropSoundId = 0;
	uint16 CollectSoundId = 0;
	uint8 Rarity = 0;
	uint32 BounceCount = 0;
	float LifeElapsed = 0.0f;
	float SpinElapsed = 0.0f;
	float FlashElapsed = 0.0f;
	float Gravity = 0.0f;
	float Height = 0.0f;
	float Distance = 0.0f;
	bool bDead = false;
	mm::Vec3 Velocity = mm::Vec3::Zero;
	fw::EffectHandle EffectHandle;
};

MM_NAMESPACE_END()
