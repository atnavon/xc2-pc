#include "GfMenuElementalComboAdapter.h"

#include "GfBdat_BTL_ElementalEffect.h"
#include "GfBdat_MSG_btl_elementaleffect_ms.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfObjPropertyEnemy.h"
#include "GfObjUtil.h"

class GfMenuElementalComboReferenceRouteConverter : public IGfMenuElementalComboConverter
{
public:
	MM_RTTI_CHILD(GfMenuElementalComboReferenceRouteConverter, IGfMenuElementalComboConverter);

	virtual uint32 GetElementalComboId() override
	{
		GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(GfMenuManager::GetTargetObjHandle());

		if (not PropertyEnemy)
		{
			return 0;
		}

		if (not PropertyEnemy->ElementalComboId or PropertyEnemy->ElementalComboStage == 0)
		{
			return 0;
		}

		return PropertyEnemy->ElementalComboId;
	}

	virtual uint32 GetRouteElementalComboId() override
	{
		return GfMenuReference::GetElementalComboRouteId(RouteIndex);
	}

	virtual uint32 GetRouteIndex() override
	{
		return RouteIndex;
	}

	uint32 RouteIndex;
};

GfMenuElementalComboAdapter* GfMenuElementalComboAdapter::Create(ui::ObjHandle InObjHandle, GfMenuElementalComboAdapterMode InMode, uint32 InRouteIndex, uint32 InRouteElementalComboId, uint32 InElementalComboId, bool bInAutoUpdate)
{
	bool (GfMenuElementalComboAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuElementalComboAdapterMode_Img_RouteIcon:
			Callback = &GfMenuElementalComboAdapter::Update_Img_RouteIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuElementalComboAdapterMode_Text_RouteEffectName:
			Callback = &GfMenuElementalComboAdapter::Update_Text_RouteEffectName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuElementalComboAdapterMode_Disp_RoutePassed:
			Callback = &GfMenuElementalComboAdapter::Update_Disp_RoutePassed;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuElementalComboAdapterMode_Disp_RouteCurrent:
			Callback = &GfMenuElementalComboAdapter::Update_Disp_RouteCurrent;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuElementalComboAdapter* Adapter = mm::New<GfMenuElementalComboAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->RouteIndex = InRouteIndex;
	Adapter->RouteElementalComboId = InRouteElementalComboId;
	Adapter->ElementalComboId = InElementalComboId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuElementalComboAdapter* GfMenuElementalComboAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuElementalComboAdapterMode InMode, IGfMenuElementalComboConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuElementalComboAdapter* Adapter = GfMenuElementalComboAdapter::Create(InObjHandle, InMode, InConverter->GetRouteIndex(), InConverter->GetRouteElementalComboId(), InConverter->GetElementalComboId(), bInAutoUpdate);

	if (Adapter)
	{
		Adapter->Converter = InConverter;
	}
	else
	{
		mm::Delete(GfMem_Program, InConverter);
	}

	return Adapter;
}

GfMenuElementalComboAdapter* GfMenuElementalComboAdapter::CreateFromReferenceRoute(ui::ObjHandle InObjHandle, GfMenuElementalComboAdapterMode InMode, uint32 InRouteIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuElementalComboReferenceRouteConverter* Converter = mm::New<GfMenuElementalComboReferenceRouteConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->RouteIndex = InRouteIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuElementalComboAdapter::GfMenuElementalComboAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, true, bInAutoUpdate)
{
}

GfMenuElementalComboAdapter::~GfMenuElementalComboAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuElementalComboAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewElementalComboId = Converter->GetElementalComboId();
		uint32 NewRouteElementalComboId = Converter->GetRouteElementalComboId();

		if (ElementalComboId != NewElementalComboId or RouteElementalComboId != NewRouteElementalComboId)
		{
			ElementalComboId = NewElementalComboId;
			RouteElementalComboId = NewRouteElementalComboId;

			SetUpdate();
		}
	}

	if (IsUpdate()
		and Callback
		and (GfMenuManager::IsBattleState(GfMenuBattleState_PlayerBattle) or GfMenuManager::IsBattleState(GfMenuBattleState_Battle)))
	{
		bool bDisp = false;

		if (ElementalComboId and RouteElementalComboId)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuElementalComboAdapter::Update_Img_RouteIcon()
{
	GfAttribute Attribute = GfMenuObjUtil::GetElementalComboAttribute(RouteElementalComboId);

	SetNumber(Attribute);

	return true;
}

bool GfMenuElementalComboAdapter::Update_Text_RouteEffectName()
{
	GfAttribute Attribute = GfMenuObjUtil::GetElementalComboAttribute(RouteElementalComboId);

	if (not Attribute)
	{
		return false;
	}

	SetText(ui::Str(btl_elementaleffect_ms, BTL_ElementalEffect_Name(Attribute)));

	return true;
}

bool GfMenuElementalComboAdapter::Update_Disp_RoutePassed()
{
	uint32 CurrentRouteIndex = GfMenuReference::GetElementalComboRouteIndex(ElementalComboId);

	if (CurrentRouteIndex == RouteIndex)
	{
		return true;
	}

	switch (RouteIndex)
	{
		case 0:
			return true;
		case 1:
			return mm::OneOf(CurrentRouteIndex, 0, 3, 4);
		case 2:
			return mm::OneOf(CurrentRouteIndex, 0, 5, 6);
		case 3:
		case 4:
			return mm::OneOf(CurrentRouteIndex, 0, 1);
		case 5:
		case 6:
			return mm::OneOf(CurrentRouteIndex, 0, 2);
	}

	return false;
}

bool GfMenuElementalComboAdapter::Update_Disp_RouteCurrent()
{
	return RouteIndex == GfMenuReference::GetElementalComboRouteIndex(ElementalComboId);
}
