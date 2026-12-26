#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfAssetFactory : public mm::NoInstance
{
public:
	static GfAssetHandle CreateMap(const GfObjParamsMap& InParams);
	static GfAssetHandle CreateDriver(const GfObjParamsDriver& InParams);
	static GfAssetHandle CreateBlade(const GfObjParamsBlade& InParams);
	static GfAssetHandle CreateEnemy(const GfObjParamsEnemy& InParams);
	static GfAssetHandle CreateNpc(const GfObjParamsNpc& InParams);
	static GfAssetHandle CreateMob(const GfObjParamsMob& InParams);
	static GfAssetHandle CreateGimmick(const GfObjParamsGimmick& InParams);
	static GfAssetHandle CreateFieldObj(const GfObjParamsFieldObj& InParams);
	static GfAssetHandle CreateWeapon(const GfObjParamsWeapon& InParams);
	static GfAssetHandle CreateEventObj(const GfObjParamsEventObj& InParams);
	static GfAssetHandle CreateEnemyWeapon(const GfObjParamsEnemyWeapon& InParams);
	static GfAssetHandle CreateBelonging(const GfObjParamsBelonging& InParams);
	static GfAssetHandle CreateExtra(const GfObjParamsExtra& InParams);
	static GfAssetHandle CreateUI(const GfObjParamsUI& InParams);
};

MM_NAMESPACE_END()
