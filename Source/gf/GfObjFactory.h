#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfObjFactory : public mm::NoInstance
{
public:
	static GfObjHandle CreateMap(GfObjParamsMap& InParams);
	static GfObjHandle CreateMapPart();
	static GfObjHandle CreateDriver(GfObjParamsDriver& InParams);
	static GfObjHandle CreateBlade(GfObjParamsBlade& InParams);
	static GfObjHandle CreateEnemy(GfObjParamsEnemy& InParams);
	static GfObjHandle CreateNpc(GfObjParamsNpc& InParams);
	static GfObjHandle CreateGmkNpc(const bdat::Sheet* InSheet, uint32 InId);
	static GfObjHandle CreateMob(GfObjParamsMob& InParams);
	static GfObjHandle CreateMobNull();
	static GfObjHandle CreateGmkEnemy(uint32 InArrangeId, int8 InLevelRev, uint16 InPriority, const mm::Vec3& InPosition, const mm::Vec3& InRotation, bool bInFadeIn);
	static GfObjHandle CreateSummonEnemy(uint32 InArrangeId, const mm::Vec3& InPosition, const mm::Vec3& InRotation, bool bInFadeIn);
	static GfObjHandle CreateGmkMob(uint32 InId, uint16 InMountPoint, uint16 InMountResourceId, uint16 InMountPoint2, uint16 InMountResourceId1);
	static GfObjHandle CreateGmkBlade(const bdat::Sheet* InSheet, uint32 InId, uint32 InBladeId);
	static GfObjHandle CreateGmkMapObj(GfObjParamsGimmick& InParams);
	static GfObjHandle CreateGmkMapObj(const bdat::Sheet* InSheet, uint32 InId);
	static GfObjHandle CreateGmkMapGimmick(const bdat::Sheet* InSheet, uint32 InId);
	static GfObjHandle CreateGmkTreasureBox(const bdat::Sheet* InSheet, uint32 InId);
	static GfObjHandle CreateGmkEvent(const bdat::Sheet* InSheet, uint32 InId);
	static GfObjHandle CreateGmkCollection(const bdat::Sheet* InSheet, uint32 InId);
	static GfObjHandle CreateFieldObj(GfObjParamsFieldObj& InParams);
	static GfObjHandle CreateEventObj(GfObjParamsEventObj& InParams);
	static GfObjHandle CreateEnemyWeapon(GfObjParamsEnemyWeapon& InParams);
	static GfObjHandle CreateBelonging(GfObjParamsBelonging& InParams);
	static GfObjHandle CreateExtraModel(GfObjParamsExtra& InParams);
	static GfObjHandle CreateUIObj(GfObjParamsUI& InParams);
	static GfAppendHandles* CreateDriverWeapon(GfObjParamsWeapon& InParams);
	static void CreateComponent(GfObjHandle InObjHandle);
	static bool LoadedAsset(GfObjHandle InObjHandle);
	static void RebuildAsset(GfObjHandle InObjHandle);
	static void DestroyObjHandle(GfObjHandle InObjHandle);
	static void DestroyComponent(GfObjHandle InObjHandle);
};

MM_NAMESPACE_END()
