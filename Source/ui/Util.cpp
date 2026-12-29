#include "Util.h"

#include "Control.h"
#include "ControlCurveLinear.h"
#include "ControlCurveSin180.h"
#include "ControlCurveSin180Rev.h"
#include "ControlCurveSin90.h"
#include "ControlCurveSin90Rev.h"
#include "ControlCurveTriangle.h"
#include "EventManager.h"
#include "InputLayer.h"
#include "InputManager.h"
#include "IPadRead.h"
#include "Manager.h"
#include "Obj.h"
#include "ObjAcc.h"
#include "ObjImage.h"
#include "ObjLayout.h"

#include "bdat/Manager.h"

#include "fw/BdatManager.h"
#include "fw/Language.h"
#include "fw/PadManager.h"

#include "layer/AccManager.h"

#include "mm/CallStackManager.h"
#include "mm/Path.h"

void ui::Util::InitializeMemory(mm::MemHandle InMemHandle)
{
	ui::Mem_Proc = mm::CreateMemSection(InMemHandle, 0x500000, "MenuProgram", mm::MemSectionFlag_None);
#ifdef SWITCH2_EDITION
	ui::Mem_Resource = mm::CreateMemSection(InMemHandle, 0x1F400000, "MenuResource", mm::MemSectionFlag_BlockAllocator | mm::MemSectionFlag_Multithread);
#else
	ui::Mem_Resource = mm::CreateMemSection(InMemHandle, 0x15400000, "MenuResource", mm::MemSectionFlag_BlockAllocator | mm::MemSectionFlag_Multithread);
#endif
}

void ui::Util::FinalizeMemory()
{
	mm::SafeDeleteMemSection(ui::Mem_Proc);
	mm::SafeDeleteMemSection(ui::Mem_Resource);
}

void ui::Util::InitializeBdat()
{
	BdatSheets[ui::BdatSheet_MNU_ResImage] = fw::BdatManager::GetSheet("MNU_ResImage");
	BdatSheets[ui::BdatSheet_MNU_ResLayout] = fw::BdatManager::GetSheet("MNU_ResLayout");
	BdatSheets[ui::BdatSheet_MNU_ResFont] = fw::BdatManager::GetSheet("MNU_ResFont");
	BdatSheets[ui::BdatSheet_MNU_ResFontStyle] = fw::BdatManager::GetSheet("MNU_ResFontStyle");
	BdatSheets[ui::BdatSheet_MNU_ResMSProj] = fw::BdatManager::GetSheet("MNU_ResMSProj");
	BdatSheets[ui::BdatSheet_menu_ms] = fw::BdatManager::GetSheet("menu_ms");
	BdatSheets[ui::BdatSheet_MNU_Layer] = fw::BdatManager::GetSheet("MNU_Layer");
	BdatSheets[ui::BdatSheet_MNU_Layer_Dlc01] = fw::BdatManager::GetSheet("MNU_Layer_Dlc01");
	BdatSheets[ui::BdatSheet_MNU_InputPad] = fw::BdatManager::GetSheet("MNU_InputPad");
	BdatSheets[ui::BdatSheet_MNU_InputWheel] = fw::BdatManager::GetSheet("MNU_InputWheel");
	BdatSheets[ui::BdatSheet_MNU_InputPointer] = fw::BdatManager::GetSheet("MNU_InputPointer");
	BdatSheets[ui::BdatSheet_MNU_InputAct] = fw::BdatManager::GetSheet("MNU_InputAct");
	BdatSheets[ui::BdatSheet_MNU_TextProperty] = fw::BdatManager::GetSheet("MNU_TextProperty");
	BdatSheets[ui::BdatSheet_MNU_ColorList] = fw::BdatManager::GetSheet("MNU_ColorList");
	BdatSheets[ui::BdatSheet_MNU_FacePatternList] = fw::BdatManager::GetSheet("MNU_FacePatternList");
	BdatSheets[ui::BdatSheet_MNU_ResMotion] = fw::BdatManager::GetSheet("MNU_ResMotion");
	BdatSheets[ui::BdatSheet_MNU_ResUio] = fw::BdatManager::GetSheet("MNU_ResUio");
	BdatSheets[ui::BdatSheet_MNU_UioReplace] = fw::BdatManager::GetSheet("MNU_UioReplace");
}

void ui::Util::InitializeObjMap(uint32 InCapacity)
{
	ObjPointerMap.Initialize(ui::Mem_Proc, InCapacity);
}

void ui::Util::FinalizeObjMap()
{
	MM_ASSERT(not ObjPointerMap.GetSize());
	ObjPointerMap.Finalize();
}

ui::ObjHandle ui::Util::RegisterObj(ui::Obj* InObj)
{
	ui::ObjHandle Handle;

	Handle.Handle = ObjPointerMap.Add(InObj);

	return Handle;
}

void ui::Util::UnregisterObj(ui::ObjHandle InHandle)
{
	ui::ObjAcc ObjAcc(InHandle);

	if (not ObjAcc)
	{
		return;
	}

	if (ObjAcc.IsDuplicate())
	{
		if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(ObjAcc))
		{
			ui::InputManager::Get().MigrateInput(InputHandle, ui::ObjHandle());
		}
	}

	ui::EventManager::Get().RemoveObjListeners(InHandle);

	ObjPointerMap.Remove(InHandle.Handle);
}

mm::Str128 ui::Util::MakeMenuPath(const char* InFileName, const char* InFolder, const char* InExtension)
{
	mm::Str128 Path = mm::Str128::Format("/menu/%s/%s", InFolder, InFileName);

	if (not Path.Contains(InExtension))
	{
		Path.Append(InExtension);
	}

	int32 FileNameIndex = mm::Path::FindFileNameIndex(Path);

	if (FileNameIndex != NO_INDEX)
	{
		for (uint32 i = FileNameIndex; i < Path.GetLength(); ++i)
		{
			Path[i] = mm::String::Lower(Path[i]);
		}
	}

	return Path;
}

mm::Str128 ui::Util::MakePathBuildInfo(const char* InFileName)
{
	return MakeMenuPath(InFileName, "object", ".uio");
}

mm::Str128 ui::Util::MakePathLayout(const char* InFileName)
{
	return MakeMenuPath(InFileName, "layout", ".wilay");
}

mm::Str128 ui::Util::MakePathImage(const char* InFileName)
{
	return MakeMenuPath(InFileName, "image", ".wilay");
}

mm::Str128 ui::Util::MakePathMotion(const char* InFileName)
{
	return MakeMenuPath(InFileName, "motion", ".uim");
}

mm::Str128 ui::Util::MakePathParticle(const char* InFileName)
{
	return MakeMenuPath(InFileName, "particle", ".uip");
}

mm::Str128 ui::Util::MakePathFontData(const char* InFileName)
{
	return MakeMenuPath(InFileName, "font", ".wifnt");
}

mm::Str128 ui::Util::MakePathFontStyle(const char* InFileName)
{
	return MakeMenuPath(InFileName, "font", ".wisty");
}

mm::Str128 ui::Util::MakePathMSProj(const char* InFileName)
{
	return MakeMenuPath(InFileName, "msproj", ".msbp");
}

mm::Str128 ui::Util::MakePathEnv(const char* InFileName)
{
	mm::Str128 Path = mm::Str128::Format("/map/%s", InFileName);

	if (not Path.Contains(".wismhd"))
	{
		Path.Append(".wismhd");
	}

	int32 FileNameIndex = mm::Path::FindFileNameIndex(Path);

	if (FileNameIndex != NO_INDEX)
	{
		for (uint32 i = FileNameIndex; i < Path.GetLength(); ++i)
		{
			Path[i] = mm::String::Lower(Path[i]);
		}
	}

	return Path;
}

void ui::Util::EnableExpansion(uint32 InExpansionIndex)
{
	mm::Bit::Set(ExpansionEnableBitmap, InExpansionIndex);
}

bool ui::Util::IsEnableExpansion(uint32 InExpansionIndex)
{
	return mm::Bit::Test(ExpansionEnableBitmap, InExpansionIndex);
}

const bdat::Sheet* ui::Util::GetBdatSheet(ui::BdatSheet InType)
{
	return BdatSheets[InType];
}

const bdat::Sheet* ui::Util::GetLayerBdatSheet(uint32 InExpansionIndex)
{
	if (not IsEnableExpansion(InExpansionIndex))
	{
		return nullptr;
	}

	switch (InExpansionIndex)
	{
		case 0:
			return ui::Util::GetBdatSheet(ui::BdatSheet_MNU_Layer);
		case 1:
			return ui::Util::GetBdatSheet(ui::BdatSheet_MNU_Layer_Dlc01);
	}

	return nullptr;
}

const char* ui::Util::GetRootFolder()
{
	return "menu";
}

static ui::ControlCurveLinear CurveLinear;
static ui::ControlCurveSin90 CurveSin90;
static ui::ControlCurveSin90Rev CurveSin90Rev;
static ui::ControlCurveTriangle CurveTriangle;
static ui::ControlCurveSin180 CurveSin180;
static ui::ControlCurveSin180Rev CurveSin180Rev;

ui::ControlCurve* ui::Util::GetCurve(ui::CurveType InType)
{
	switch (InType)
	{
		case ui::CurveType_Linear:
			return &CurveLinear;
		case ui::CurveType_Sin90:
			return &CurveSin90;
		case ui::CurveType_Sin90Rev:
			return &CurveSin90Rev;
		case ui::CurveType_Triangle:
			return &CurveTriangle;
		case ui::CurveType_Sin180:
			return &CurveSin180;
		case ui::CurveType_Sin180Rev:
			return &CurveSin180Rev;
	}

	return nullptr;
}

uint32 ui::Util::GetGroupPriority(ui::GroupType InGroupType)
{
	return (InGroupType * ui::PRIORITY_MAX) + 1;
}

ui::Obj* ui::Util::GetObj(ui::ObjHandle InObjHandle)
{
	return ObjPointerMap.GetValue<ui::Obj>(InObjHandle.Handle);
}

ui::ObjImage* ui::Util::GetImageObj(ui::ObjHandle InObjHandle)
{
	ui::Obj* Obj = ObjPointerMap.GetValue<ui::Obj>(InObjHandle.Handle);

	return mm::RTTI::Cast<ui::ObjImage>(Obj);
}

ui::ObjLayout* ui::Util::GetLayoutObj(ui::ObjHandle InObjHandle)
{
	ui::Obj* Obj = ObjPointerMap.GetValue<ui::Obj>(InObjHandle.Handle);

	return mm::RTTI::Cast<ui::ObjLayout>(Obj);
}

bool ui::Util::IsValidObj(ui::ObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return false;
	}

	return ObjPointerMap.IsValid(InObjHandle.Handle);
}

bool ui::Util::IsTerminateObj(ui::ObjHandle InObjHandle)
{
	if (ui::Obj* Obj = ObjPointerMap.GetValue<ui::Obj>(InObjHandle.Handle))
	{
		return Obj->IsTerm();
	}

	return false;
}

ui::Obj* ui::Util::SearchChildObj(ui::ObjHandle InObjHandle, const ui::Name& InName)
{
	if (ui::ObjLayout* LayoutObj = GetLayoutObj(InObjHandle))
	{
		return LayoutObj->SearchChildObj(InName);
	}

	return nullptr;
}

ui::ObjHandle ui::Util::SearchChild(ui::ObjHandle InObjHandle, const ui::Name& InName)
{
	if (ui::ObjLayout* LayoutObj = GetLayoutObj(InObjHandle))
	{
		return LayoutObj->SearchChild(InName);
	}

	return ui::ObjHandle();
}

void ui::Util::DockObj(ui::ObjHandle InObjHandle, ui::ObjHandle InDockToObjHandle, ui::DockMode InMode, bool bInAbsolute)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return;
	}

	ui::ObjAcc DockToObjAcc(InDockToObjHandle);

	if (not DockToObjAcc)
	{
		return;
	}

	mm::Vec2i16 Size = ObjAcc.GetSize(true);
	mm::Vec2i16 HalfSize(mm::Math::Abs(Size.X) / 2, mm::Math::Abs(Size.Y) / 2);
	mm::Recti16 DockRect = DockToObjAcc.GetRect(bInAbsolute, true);
	mm::Vec2i16 DockHalfSize(mm::Math::Abs(DockRect.Size.X) / 2, mm::Math::Abs(DockRect.Size.Y) / 2);
	mm::Vec2i16 DockPos = DockRect.Pos + DockHalfSize;

	switch (InMode)
	{
		case ui::DockMode_Center:
			break;
		case ui::DockMode_Left:
			DockPos.X = DockRect.Pos.X - HalfSize.X;
			break;
		case ui::DockMode_Right:
			DockPos.X = DockRect.Pos.X + (DockHalfSize.X * 2) + HalfSize.X;
			break;
		case ui::DockMode_Bottom:
			DockPos.Y = DockRect.Pos.Y - HalfSize.Y;
			break;
		case ui::DockMode_Top:
			DockPos.Y = DockRect.Pos.Y + (DockHalfSize.Y * 2) + HalfSize.Y;
			break;
		default:
			return;
	}

	ObjAcc.SetPositionCenter(DockPos);
}

bool ui::Util::AttachPlugin(ui::ObjHandle InObjHandle, ui::ObjPlugin* InPlugin)
{
	if (ui::Obj* Obj = GetObj(InObjHandle))
	{
		Obj->AttachPlugin(InPlugin);

		return true;
	}

	return false;
}

bool ui::Util::DetachPlugin(ui::ObjHandle InObjHandle, ui::ObjPlugin* InPlugin)
{
	if (ui::Obj* Obj = GetObj(InObjHandle))
	{
		Obj->DetachPlugin(InPlugin);

		return true;
	}

	return false;
}

bool ui::Util::CheckNumberTextFormat(const char* InFormat, uint32 InNumberCount)
{
	uint32 FormatLength = mm::String::Length(InFormat);
	uint32 FormatCount = 0;
	bool bInFormat = false;

	for (uint32 i = 0; i < FormatLength; ++i)
	{
		char Char = InFormat[i];

		if (Char == '%')
		{
			bInFormat = not bInFormat;
		}
		else if (bInFormat)
		{
			if (mm::OneOf(Char, '-', '.') or mm::Math::IsWithin(Char, '0', '9'))
			{
			}
			else if (mm::OneOf(Char, 's', 'd'))
			{
				FormatCount++;

				if (FormatCount == InNumberCount)
				{
					return true;
				}
			}
			else
			{
				bInFormat = false;
			}
		}
	}

	return false;
}

const fw::PadData& ui::Util::GetPadData()
{
	if (ui::Manager* Manager = ui::Manager::GetPtr())
	{
		if (ui::IPadRead* PadRead = Manager->GetPadRead())
		{
			return PadRead->IPadRead_GetControlPadData();
		}
	}

	return fw::PadManager::GetControlPadData();
}

ml::PadButtonBitmap ui::Util::GetButtonBitmap(ui::InputButtonType InType, bool bInLThumbMove)
{
	if (InType == ui::InputButtonType_None)
	{
		return ml::PadButtonBitmap();
	}

	static ml::PadButtonBitmap ConversionTable[] =
	{
		ml::PadButtonBitmap(),
		ml::PadButton_A,
		ml::PadButton_B,
		ml::PadButton_A,
		ml::PadButton_B,
		ml::PadButton_X,
		ml::PadButton_Y,
		ml::PadButton_Up,
		ml::PadButton_Down,
		ml::PadButton_Right,
		ml::PadButton_Left,
		ml::PadButton_L1,
		ml::PadButton_L2,
		ml::PadButton_L3,
		ml::PadButton_R1,
		ml::PadButton_R2,
		ml::PadButton_R3,
		ml::PadButton_Plus,
		ml::PadButton_Minus,
		ml::PadButton_LThumbUp,
		ml::PadButton_LThumbDown,
		ml::PadButton_LThumbRight,
		ml::PadButton_LThumbLeft,
		ml::PadButton_RThumbUp,
		ml::PadButton_RThumbDown,
		ml::PadButton_RThumbRight,
		ml::PadButton_RThumbLeft,
	};

	MM_ASSERT(mm::CountOf(ConversionTable) == ui::InputButtonType_COUNT);

	ml::PadButtonBitmap ButtonBitmap = ConversionTable[InType];

	if (bInLThumbMove)
	{
		switch (InType)
		{
			case ui::InputButtonType_Up:
				ButtonBitmap.Set(ml::PadButton_LThumbUp);
				break;
			case ui::InputButtonType_Down:
				ButtonBitmap.Set(ml::PadButton_LThumbDown);
				break;
			case ui::InputButtonType_Right:
				ButtonBitmap.Set(ml::PadButton_LThumbRight);
				break;
			case ui::InputButtonType_Left:
				ButtonBitmap.Set(ml::PadButton_LThumbLeft);
				break;
		}
	}

	return ButtonBitmap;
}

mm::Vec2i16 ui::Util::GetScreenSize()
{
	layer::AccManager ManagerAcc;

	return mm::Vec2i16(ManagerAcc.GetInternalScreenSize());
}

float ui::Util::GetRenderScale()
{
	layer::AccManager ManagerAcc;

	return ManagerAcc.GetRenderScale();
}

float ui::Util::GetHUDScale()
{
	return bHUDScaleEnable ? HUDScale : 1.0f;
}

char ui::Util::GetMoneySeparator(fw::LanguageType InLanguageType)
{
	switch (InLanguageType)
	{
		case fw::LanguageType_GB:
		case fw::LanguageType_CN:
		case fw::LanguageType_KO:
		case fw::LanguageType_TW:
		case fw::LanguageType_US:
			return ',';
		case fw::LanguageType_FR:
		case fw::LanguageType_ES:
			return ' ';
		case fw::LanguageType_DE:
		case fw::LanguageType_IT:
			return '.';
	}

	return '\0';
}

uint64 ui::Util::TimeToUITime(float InTimeSeconds)
{
	return InTimeSeconds * 1000.0f;
}

void ui::Util::SetSafeMargin(const mm::Vec2i16& InSize)
{
	SafeMargin = InSize;
}

void ui::Util::SetHUDScale(float InScale)
{
	HUDScale = InScale;
}

void ui::Util::SetHUDScaleEnable(bool bInEnable)
{
	bHUDScaleEnable = bInEnable;
}

bool ui::Util::AdjustScreen(mm::Recti16& InOutRect)
{
	mm::Vec2i16 PosMin = SafeMargin;
	mm::Vec2i16 PosMax = GetScreenSize() - SafeMargin - InOutRect.Size;

	if (mm::Vec2i16::IsWithin(InOutRect.Pos, PosMin, PosMax))
	{
		return false;
	}

	InOutRect.Pos = mm::Vec2i16::Clamp(InOutRect.Pos, PosMin, PosMax);

	return true;
}

bool ui::Util::AdjustRect(mm::Recti16& InOutRect, const mm::Recti16& InClampRect)
{
	mm::Vec2i16 PosMin = InClampRect.Pos;
	mm::Vec2i16 PosMax = PosMin + InClampRect.Size - InOutRect.Size;

	if (mm::Vec2i16::IsWithin(InOutRect.Pos, PosMin, PosMax))
	{
		return false;
	}

	InOutRect.Pos = mm::Vec2i16::Clamp(InOutRect.Pos, PosMin, PosMax);

	return true;
}
