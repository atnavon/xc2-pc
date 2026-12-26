#include "GfAssetFactory.h"

#include "GfAssetManager.h"
#include "GfAssetSetupBelonging.h"
#include "GfAssetSetupBlade_Event.h"
#include "GfAssetSetupBlade_UI.h"
#include "GfAssetSetupBlade.h"
#include "GfAssetSetupDriver_Event.h"
#include "GfAssetSetupDriver_Salvage.h"
#include "GfAssetSetupDriver_UI.h"
#include "GfAssetSetupDriver.h"
#include "GfAssetSetupEnemy_Blade.h"
#include "GfAssetSetupEnemy_Event.h"
#include "GfAssetSetupEnemy.h"
#include "GfAssetSetupEnemyWeapon.h"
#include "GfAssetSetupEventObj.h"
#include "GfAssetSetupExtra.h"
#include "GfAssetSetupFieldObj.h"
#include "GfAssetSetupGimmick.h"
#include "GfAssetSetupMap.h"
#include "GfAssetSetupMob_Event.h"
#include "GfAssetSetupMob.h"
#include "GfAssetSetupNpc_Event.h"
#include "GfAssetSetupNpc.h"
#include "GfAssetSetupUI.h"
#include "GfAssetSetupWeapon_EventCutscene.h"
#include "GfAssetSetupWeapon.h"
#include "GfObjSetupBelonging.h"
#include "GfObjSetupBlade.h"
#include "GfObjSetupDriver.h"
#include "GfObjSetupEnemy.h"
#include "GfObjSetupEnemyWeapon.h"
#include "GfObjSetupEventObj.h"
#include "GfObjSetupExtra.h"
#include "GfObjSetupFieldObj.h"
#include "GfObjSetupGimmick.h"
#include "GfObjSetupMap.h"
#include "GfObjSetupMob.h"
#include "GfObjSetupNpc.h"
#include "GfObjSetupUI.h"
#include "GfObjSetupWeapon.h"

template <C_Derived<GfAssetSetup> TSetupType, typename TParamsType>
static GfAssetHandle CreateAssetPack(const TParamsType& InParams)
{
	GfAssetHandle AssetHandle = GfAssetManager::CreateAsset(InParams);

	if (InParams.AssetSetup)
	{
		TSetupType* AssetSetup = mm::RTTI::Cast<TSetupType>(InParams.AssetSetup);

		AssetSetup->Initialize(AssetHandle, InParams);

		return AssetSetup->GetAssetHandle();
	}
	else
	{
		TSetupType AssetSetup;

		AssetSetup.Initialize(AssetHandle, InParams);

		return AssetSetup.GetAssetHandle();
	}
};

GfAssetHandle GfAssetFactory::CreateMap(const GfObjParamsMap& InParams)
{
	return CreateAssetPack<GfAssetSetupMap>(InParams);
}

GfAssetHandle GfAssetFactory::CreateDriver(const GfObjParamsDriver& InParams)
{
	if (GfObjUseIsEvent(InParams.Use))
	{
		return CreateAssetPack<GfAssetSetupDriver_Event>(InParams);
	}
	else if (GfObjUseIsSalvage(InParams.Use))
	{
		return CreateAssetPack<GfAssetSetupDriver_Salvage>(InParams);
	}
	else if (GfObjUseIsUI(InParams.Use) and not GfObjUseIsChainAttack(InParams.Use))
	{
		return CreateAssetPack<GfAssetSetupDriver_UI>(InParams);
	}
	else
	{
		return CreateAssetPack<GfAssetSetupDriver>(InParams);
	}
}

GfAssetHandle GfAssetFactory::CreateBlade(const GfObjParamsBlade& InParams)
{
	if (GfObjUseIsEvent(InParams.Use))
	{
		return CreateAssetPack<GfAssetSetupBlade_Event>(InParams);
	}
	else if (GfObjUseIsUI(InParams.Use))
	{
		return CreateAssetPack<GfAssetSetupBlade_UI>(InParams);
	}
	else
	{
		return CreateAssetPack<GfAssetSetupBlade>(InParams);
	}
}

GfAssetHandle GfAssetFactory::CreateEnemy(const GfObjParamsEnemy& InParams)
{
	if (GfObjUseIsEvent(InParams.Use))
	{
		return CreateAssetPack<GfAssetSetupEnemy_Event>(InParams);
	}
	else if (GfObjUseIsEnemyBlade(InParams.Use))
	{
		return CreateAssetPack<GfAssetSetupEnemy_Blade>(InParams);
	}
	else
	{
		return CreateAssetPack<GfAssetSetupEnemy>(InParams);
	}
}

GfAssetHandle GfAssetFactory::CreateNpc(const GfObjParamsNpc& InParams)
{
	if (GfObjUseIsEvent(InParams.Use))
	{
		return CreateAssetPack<GfAssetSetupNpc_Event>(InParams);
	}
	else
	{
		return CreateAssetPack<GfAssetSetupNpc>(InParams);
	}
}

GfAssetHandle GfAssetFactory::CreateMob(const GfObjParamsMob& InParams)
{
	if (GfObjUseIsEvent(InParams.Use))
	{
		return CreateAssetPack<GfAssetSetupMob_Event>(InParams);
	}
	else
	{
		return CreateAssetPack<GfAssetSetupMob>(InParams);
	}
}

GfAssetHandle GfAssetFactory::CreateGimmick(const GfObjParamsGimmick& InParams)
{
	return CreateAssetPack<GfAssetSetupGimmick>(InParams);
}

GfAssetHandle GfAssetFactory::CreateFieldObj(const GfObjParamsFieldObj& InParams)
{
	return CreateAssetPack<GfAssetSetupFieldObj>(InParams);
}

GfAssetHandle GfAssetFactory::CreateWeapon(const GfObjParamsWeapon& InParams)
{
	if (InParams.Use == GfObjUse_EventCutscene)
	{
		return CreateAssetPack<GfAssetSetupWeapon_EventCutscene>(InParams);
	}
	else
	{
		return CreateAssetPack<GfAssetSetupWeapon>(InParams);
	}
}

GfAssetHandle GfAssetFactory::CreateEventObj(const GfObjParamsEventObj& InParams)
{
	return CreateAssetPack<GfAssetSetupEventObj>(InParams);
}

GfAssetHandle GfAssetFactory::CreateEnemyWeapon(const GfObjParamsEnemyWeapon& InParams)
{
	return CreateAssetPack<GfAssetSetupEnemyWeapon>(InParams);
}

GfAssetHandle GfAssetFactory::CreateBelonging(const GfObjParamsBelonging& InParams)
{
	return CreateAssetPack<GfAssetSetupBelonging>(InParams);
}

GfAssetHandle GfAssetFactory::CreateExtra(const GfObjParamsExtra& InParams)
{
	return CreateAssetPack<GfAssetSetupExtra>(InParams);
}

GfAssetHandle GfAssetFactory::CreateUI(const GfObjParamsUI& InParams)
{
	return CreateAssetPack<GfAssetSetupUI>(InParams);
}
