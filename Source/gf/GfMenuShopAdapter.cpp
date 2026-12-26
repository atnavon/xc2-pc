#include "GfMenuShopAdapter.h"

#include "GfBdat_MNU_ShopCategoryName.h"
#include "GfBdat_MNU_ShopChange.h"
#include "GfBdat_MNU_ShopNormal.h"
#include "GfBdat_MSG_fld_shopname.h"
#include "GfBdat_MSG_menu_shop_category.h"
#include "GfDataShop.h"
#include "GfItemUtil.h"
#include "GfMenuItemUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"

#include "bdat/Sheet.h"

#include "ui/Str.h"

class GfMenuShopReferenceConverter : public IGfMenuShopConverter
{
public:
	MM_RTTI_CHILD(GfMenuShopReferenceConverter, IGfMenuShopConverter);

	virtual uint32 GetShopId() override
	{
		return GfMenuReference::GetShop();
	}
};

class GfMenuShopReferenceNumberConverter : public IGfMenuShopConverter
{
public:
	MM_RTTI_CHILD(GfMenuShopReferenceNumberConverter, IGfMenuShopConverter);

	virtual uint32 GetShopId() override
	{
		return ShopIdRef->GetValue();
	}

	mm::Ref<GfMenuReferenceNumber> ShopIdRef;
};

GfMenuShopAdapter* GfMenuShopAdapter::Create(ui::ObjHandle InObjHandle, GfMenuShopAdapterMode InMode, uint32 InShopId, bool bInAutoUpdate)
{
	bool (GfMenuShopAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuShopAdapterMode_Text_Name:
			Callback = &GfMenuShopAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuShopAdapterMode_Text_CategoryName:
			Callback = &GfMenuShopAdapter::UpdateCategory_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuShopAdapterMode_Img_Icon:
			Callback = &GfMenuShopAdapter::Update_Img_Icon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuShopAdapterMode_Img_CategoryIcon:
			Callback = &GfMenuShopAdapter::Update_Img_CategoryIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuShopAdapterMode_Disp_Owner:
			Callback = &GfMenuShopAdapter::Update_Disp_Owner;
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

	GfMenuShopAdapter* Adapter = mm::New<GfMenuShopAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->ShopId = InShopId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuShopAdapter* GfMenuShopAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuShopAdapterMode InMode, IGfMenuShopConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuShopAdapter* Adapter = GfMenuShopAdapter::Create(InObjHandle, InMode, InConverter->GetShopId(), bInAutoUpdate);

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

GfMenuShopAdapter* GfMenuShopAdapter::CreateFromReference(ui::ObjHandle InObjHandle, GfMenuShopAdapterMode InMode, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuShopReferenceConverter* Converter = mm::New<GfMenuShopReferenceConverter>(MM_TAG_ALLOC(GfMem_Program));

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuShopAdapter* GfMenuShopAdapter::CreateFromReference(ui::ObjHandle InObjHandle, GfMenuShopAdapterMode InMode, GfMenuReferenceNumber* InShopIdRef, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuShopReferenceNumberConverter* Converter = mm::New<GfMenuShopReferenceNumberConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->ShopIdRef = InShopIdRef;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuShopAdapter::GfMenuShopAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuShopAdapter::~GfMenuShopAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuShopAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewShopId = Converter->GetShopId();

		if (ShopId != NewShopId)
		{
			ShopId = NewShopId;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (GfDataShop::IsValid(ShopId))
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuShopAdapter::Update_Text_Name()
{
	ui::Str Name = GfDataShop::GetName(ShopId);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuShopAdapter::UpdateCategory_Text_Name()
{
	uint32 IconId = GfDataShop::GetIcon(ShopId);

	if (not IconId)
	{
		return false;
	}

	uint32 TextId = 0;

	for (uint32 IterCategoryId : MNU_ShopCategoryName)
	{
		if (IconId == MNU_ShopCategoryName_icon_id(IterCategoryId))
		{
			TextId = MNU_ShopCategoryName_name(IterCategoryId);

			break;
		}
	}

	SetText(ui::Str(menu_shop_category, TextId));

	return true;
}

bool GfMenuShopAdapter::Update_Img_Icon()
{
	uint32 IconId = GfDataShop::GetIcon(ShopId);

	if (not IconId)
	{
		return false;
	}

	GfShopType ShopType = GfDataShop::GetType(ShopId);

	if (not mm::OneOf(ShopType, GfShopType_Store, GfShopType_Orb))
	{
		return false;
	}

	GfItemType ItemType;
	uint32 Category;

	if (not GfMenuItemUtil::ConvShopIcon(IconId, ItemType, Category))
	{
		return false;
	}

	uint32 IconIndex;

	if (not GfMenuItemUtil::GetIconIndex(ItemType, Category, IconIndex, false))
	{
		return false;
	}

	SetNumber(IconIndex);

	return true;
}

bool GfMenuShopAdapter::Update_Img_CategoryIcon()
{
	uint32 IconId = GfDataShop::GetIcon(ShopId);
	GfShopType ShopType = GfDataShop::GetType(ShopId);
	uint32 IconIndex = 0;

	if (ShopType == GfShopType_Store)
	{
		if (IconId != GfIconId_ShopExchangeQuest)
		{
			return false;
		}

		IconIndex = 5;
	}
	else if (ShopType == GfShopType_Exchange)
	{
		uint32 ShopExchangeId = GfDataShop::GetTableId(ShopId);

		if (not ShopExchangeId)
		{
			return false;
		}

		if (MNU_ShopChange_LinkQuestTask(ShopExchangeId))
		{
			IconIndex = 4;
		}
		else if (IconId == GfIconId_ShopExchangeQuest)
		{
			IconIndex = 5;
		}
		else if (IconId == GfIconId_ShopExchangeCook)
		{
			IconIndex = 6;
		}
		else if (IconId == GfIconId_ShopExchangeCraft)
		{
			IconIndex = 7;
		}
		else
		{
			IconIndex = 2;
		}
	}
	else if (ShopType == GfShopType_Inn)
	{
		IconIndex = 3;
	}

	if (IconIndex == 0)
	{
		return false;
	}

	SetNumber(IconIndex);

	return true;
}

bool GfMenuShopAdapter::Update_Disp_Owner()
{
	if (GfDataShop::GetType(ShopId) != GfShopType_Store)
	{
		return false;
	}

	uint32 ShopStoreId = GfDataShop::GetTableId(ShopId);

	if (not ShopStoreId)
	{
		return false;
	}

	uint32 ItemId = MNU_ShopNormal_PrivilegeItem(ShopStoreId);

	if (not ItemId)
	{
		return false;
	}

	if (not GfItemUtil::GetBoxItemCount(ItemId))
	{
		return false;
	}

	return true;
}
