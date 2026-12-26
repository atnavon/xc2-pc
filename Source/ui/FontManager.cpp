#include "FontManager.h"

#include "BuildInfoBdat.h"
#include "Obj.h"
#include "ResourcePack.h"
#include "Util.h"

#include "bdat/Manager.h"
#include "bdat/Sheet.h"

#include "fw/CommonResource.h"

#include "layer/AccFontStyleSet.h"
#include "layer/AccManager.h"
#include "layer/FontStyleSet.h"

#include "ms/Project.h"

ui::FontManager::FontManager()
{
	FacePatterns.Initialize(ui::Mem_Proc, 8);
}

ui::FontManager::~FontManager()
{
	for (ui::FontFamily& FontFamily : FontFamilies)
	{
		mm::Release(FontFamily.LayerFamily);
	}

	mm::Release(LayerStyleSet);
	mm::Release(LayerColorMap);
	mm::Release(LayerIconSet);
}

void ui::FontManager::Update()
{
	if (bInitialized)
	{
		return;
	}

	if (not ResourcePack)
	{
		return;
	}

	if (ResourcePack->IsLoading())
	{
		return;
	}

	layer::AccManager ManagerAcc;

	const bdat::Sheet* FontSetSheet = bdat::Manager::GetSheet(ResourcePack->GetName());
	const bdat::Sheet* ImageResourceSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_ResImage);
	const bdat::Sheet* FontDataResourceSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_ResFont);
	const bdat::Sheet* FontStyleResourceSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_ResFontStyle);

	for (uint32 IterFontSetId : FontSetSheet)
	{
		uint8 Type = FontSetSheet->GetUInt8("type", IterFontSetId);
		uint32 FileId = FontSetSheet->GetUInt16("resource", IterFontSetId);

		switch (Type)
		{
			case ui::ObjType_ImageDataOnly:
			{
				const char* FileName = ImageResourceSheet->GetString("file", FileId);

				if (fw::CommonResource* Resource = ResourcePack->SearchResource(ui::Util::MakePathImage(FileName)))
				{
					uint8 ImageType = FontSetSheet->GetUInt8("image_type", IterFontSetId);

					if (ImageType == 1)
					{
						LayerColorMap = ManagerAcc.CreateFontColorMap(Resource->GetAssetData());
					}
					else if (ImageType == 2)
					{
						LayerIconSet = ManagerAcc.CreateFontIconSet(Resource->GetAssetData());
					}
				}

				break;
			}
			case ui::ObjType_FontFamily:
			{
				const char* FileName = FontDataResourceSheet->GetString("file", FileId);

				if (fw::CommonResource* Resource = ResourcePack->SearchResource(ui::Util::MakePathFontData(FileName)))
				{
					ui::FontFamily& FontData = FontFamilies.Add();

					FontData.FileId = FileId;
					FontData.NameHash = mm::String::Hash(FileName);
					FontData.LayerFamily = ManagerAcc.CreateFontFamily(Resource->GetAssetData());
				}

				break;
			}
			case ui::ObjType_FontStyleSet:
			{
				const char* FileName = FontStyleResourceSheet->GetString("file", FileId);

				if (fw::CommonResource* Resource = ResourcePack->SearchResource(ui::Util::MakePathFontStyle(FileName)))
				{
					LayerStyleSet = ManagerAcc.CreateFontStyleSet(Resource->GetAssetData());
				}

				break;
			}
			case ui::ObjType_MSProj:
			{
				const char* FileName = FontStyleResourceSheet->GetString("file", FileId);

				if (fw::CommonResource* Resource = ResourcePack->SearchResource(ui::Util::MakePathMSProj(FileName)))
				{
					LoadMSBP(Resource->GetAssetData(), Resource->GetAssetSize());
				}

				break;
			}
		}
	}

	if (const bdat::Sheet* FacePatternSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_FacePatternList))
	{
		for (uint32 IterFacePatternId : FacePatternSheet)
		{
			if (const char* Name = mm::String::NullIfEmpty(FacePatternSheet->GetString("name", IterFacePatternId)))
			{
				ui::FontFacePattern& FacePattern = FacePatterns.Add();

				FacePattern.NameHash = mm::String::Hash(Name);
				FacePattern.Index = FacePatternSheet->GetUInt8("image_no", IterFacePatternId);
			}
		}
	}

	bInitialized = true;
}

void ui::FontManager::LoadFontSet(const char* InSheetName, mm::MemHandle InMemHandle)
{
	ui::BuildInfoBdat BuildInfo(InSheetName);

	ResourcePack <<= mm::New<ui::ResourcePack>(MM_TAG_ALLOC(ui::Mem_Proc), InSheetName);
	ResourcePack->Load(&BuildInfo, InMemHandle);

	if (not ResourcePack->IsValid())
	{
		mm::SafeRelease(ResourcePack);
	}

	bInitialized = false;
}

void ui::FontManager::LoadMSBP(const void* InBinData, uint32 InSize)
{
	if (not InBinData or not InSize)
	{
		return;
	}

	layer::AccFontStyleSet StyleSetAcc(LayerStyleSet);

	ms::Project Project(InBinData, InSize);

	uint32 ColorCount = Project.GetColorCount();

	if (ColorCount > 0)
	{
		mm::Vector<layer::FontStyleColor>& Colors = StyleSetAcc.CreateColors(ColorCount);

		for (uint32 i = 0; i < ColorCount; ++i)
		{
			char Name[17];
			uint32 Value;

			Project.GetColorName(i, Name, mm::CountOf(Name));
			Project.GetColorValue(i, Value);

			layer::FontStyleColor& Color = Colors.Add();

			Color.Name = Name;
			Color.Value = mm::Col3((Value & 0xFF) / 255.0f, ((Value >> 8) & 0xFF) / 255.0f, ((Value >> 16) & 0xFF) / 255.0f);
		}
	}

	uint32 GroupCount = Project.GetGroupCount();
	uint32 GroupIndex = NO_INDEX;

	for (uint32 i = 0; i < GroupCount; ++i)
	{
		uint32 Id = Project.GetGroupId(i);

		if (Id == 1)
		{
			GroupIndex = i;

			break;
		}
	}

	if (GroupIndex == NO_INDEX)
	{
		return;
	}

	uint32 TagCount = Project.GetGroupTagCount(GroupIndex);
	uint32 TagIndex = NO_INDEX;

	for (uint32 i = 0; i < TagCount; ++i)
	{
		uint32 GroupTagIndex = Project.GetGroupTag(GroupIndex, i);
		const char* Name = Project.GetTagName(GroupTagIndex);

		if (mm::String::Equals(Name, "icon"))
		{
			TagIndex = GroupTagIndex;

			break;
		}
	}

	if (TagIndex == NO_INDEX)
	{
		return;
	}

	uint32 ParamIndex = Project.GetTagParam(TagIndex, 0);

	if (ParamIndex == NO_INDEX)
	{
		return;
	}

	uint32 IconCount = Project.GetParamItemCount(ParamIndex);

	if (IconCount > 0)
	{
		mm::Vector<layer::FontStyleIcon>& Icons = StyleSetAcc.CreateIcons(IconCount);

		for (uint32 i = 0; i < IconCount; ++i)
		{
			uint32 ItemIndex = Project.GetParamItem(ParamIndex, i);

			if (ItemIndex == NO_INDEX)
			{
				continue;
			}

			layer::FontStyleIcon& Icon = Icons.Add();

			Icon.Name = Project.GetItemName(ItemIndex);
			Icon.Index = i;
		}
	}
}

bool ui::FontManager::IsLoading() const
{
	if (not ResourcePack)
	{
		return false;
	}

	return ResourcePack->IsLoading();
}

layer::Base* ui::FontManager::GetStyleSet() const
{
	return LayerStyleSet;
}

layer::Base* ui::FontManager::GetIconSet() const
{
	return LayerIconSet;
}

layer::Base* ui::FontManager::GetColorMap() const
{
	return LayerColorMap;
}

layer::Base* ui::FontManager::GetFontFamilyFromStyle(uint16 InStyleIndex) const
{
	if (not LayerStyleSet)
	{
		return nullptr;
	}

	layer::AccFontStyleSet StyleSetAcc(LayerStyleSet);

	const char* Name = StyleSetAcc.GetFamilyName(InStyleIndex);
	uint32 NameHash = mm::String::Hash(Name);

	for (const ui::FontFamily& FontFamily : FontFamilies)
	{
		if (FontFamily.NameHash == NameHash)
		{
			return FontFamily.LayerFamily;
		}
	}

	return nullptr;
}

bool ui::FontManager::GetFontStyleScale(uint16 InStyleIndex, mm::Vec2& OutScale) const
{
	if (not LayerStyleSet)
	{
		return false;
	}

	layer::AccFontStyleSet StyleSetAcc(LayerStyleSet);

	if (InStyleIndex >= StyleSetAcc.GetStyleCount())
	{
		return false;
	}

	OutScale = StyleSetAcc.GetScale(InStyleIndex);

	return true;
}

bool ui::FontManager::GetFacePatternIndex(const char* InName, uint32& OutIndex) const
{
	uint32 NameHash = mm::String::Hash(InName);

	for (const ui::FontFacePattern& FacePattern : FacePatterns)
	{
		if (FacePattern.NameHash == NameHash)
		{
			OutIndex = FacePattern.Index;

			return true;
		}
	}

	return false;
}
