#pragma once

#include "ui.h"

#include "fw/PointerMap.h"

#include "ml/Input.h"

#include "mm/InlineString.h"

MM_NAMESPACE(ui)

enum BdatSheet : uint32
{
	BdatSheet_MNU_ResImage,
	BdatSheet_MNU_ResLayout,
	BdatSheet_MNU_ResFont,
	BdatSheet_MNU_ResFontStyle,
	BdatSheet_MNU_ResMSProj,
	BdatSheet_menu_ms,
	BdatSheet_MNU_Layer,
	BdatSheet_MNU_Layer_Dlc01,
	BdatSheet_MNU_InputPad,
	BdatSheet_MNU_InputWheel,
	BdatSheet_MNU_InputPointer,
	BdatSheet_MNU_InputAct,
	BdatSheet_MNU_TextProperty,
	BdatSheet_MNU_ColorList,
	BdatSheet_MNU_FacePatternList,
	BdatSheet_MNU_ResMotion,
	BdatSheet_MNU_ResUio,
	BdatSheet_MNU_UioReplace,
	BdatSheet_COUNT,
};

enum DockMode : uint8
{
	DockMode_Center,
	DockMode_Left,
	DockMode_Right,
	DockMode_Bottom,
	DockMode_Top,
};

class Util : public mm::NoInstance
{
public:
	static void InitializeMemory(mm::MemHandle InMemHandle);
	static void FinalizeMemory();
	static void InitializeBdat();
	static void InitializeObjMap(uint32 InCapacity);
	static void FinalizeObjMap();
	static ui::ObjHandle RegisterObj(ui::Obj* InObj);
	static void UnregisterObj(ui::ObjHandle InHandle);
	static mm::Str128 MakeMenuPath(const char* InFileName, const char* InFolder, const char* InExtension);
	static mm::Str128 MakePathBuildInfo(const char* InFileName);
	static mm::Str128 MakePathLayout(const char* InFileName);
	static mm::Str128 MakePathImage(const char* InFileName);
	static mm::Str128 MakePathMotion(const char* InFileName);
	static mm::Str128 MakePathParticle(const char* InFileName);
	static mm::Str128 MakePathFontData(const char* InFileName);
	static mm::Str128 MakePathFontStyle(const char* InFileName);
	static mm::Str128 MakePathMSProj(const char* InFileName);
	static mm::Str128 MakePathEnv(const char* InFileName);
	static void EnableExpansion(uint32 InExpansionIndex);
	static bool IsEnableExpansion(uint32 InExpansionIndex);
	static const bdat::Sheet* GetBdatSheet(ui::BdatSheet InType);
	static const bdat::Sheet* GetLayerBdatSheet(uint32 InExpansionIndex);
	static const char* GetRootFolder();
	static ui::ControlCurve* GetCurve(ui::CurveType InType);
	static uint32 GetGroupPriority(ui::GroupType InGroupType);
	static ui::Obj* GetObj(ui::ObjHandle InObjHandle);
	static ui::ObjImage* GetImageObj(ui::ObjHandle InObjHandle);
	static ui::ObjLayout* GetLayoutObj(ui::ObjHandle InObjHandle);
	static bool IsValidObj(ui::ObjHandle InObjHandle);
	static bool IsTerminateObj(ui::ObjHandle InObjHandle);
	static ui::Obj* SearchChildObj(ui::ObjHandle InObjHandle, const ui::Name& InName);
	static ui::ObjHandle SearchChild(ui::ObjHandle InObjHandle, const ui::Name& InName);
	static void DockObj(ui::ObjHandle InObjHandle, ui::ObjHandle InDockToObjHandle, ui::DockMode InMode, bool bInAbsolute);
	static bool AttachPlugin(ui::ObjHandle InObjHandle, ui::ObjPlugin* InPlugin);
	static bool DetachPlugin(ui::ObjHandle InObjHandle, ui::ObjPlugin* InPlugin);
	static bool CheckNumberTextFormat(const char* InFormat, uint32 InNumberCount);
	static const fw::PadData& GetPadData();
	static ml::PadButtonBitmap GetButtonBitmap(ui::InputButtonType InType, bool bInLThumbMove);
	static mm::Vec2i16 GetScreenSize();
	static float GetRenderScale();
	static float GetHUDScale();
	static char GetMoneySeparator(fw::LanguageType InLanguageType);
	static uint64 TimeToUITime(float InTimeSeconds);
	static void SetSafeMargin(const mm::Vec2i16& InSize);
	static void SetHUDScale(float InScale);
	static void SetHUDScaleEnable(bool bInEnable);
	static bool AdjustScreen(mm::Recti16& InOutRect);
	static bool AdjustRect(mm::Recti16& InOutRect, const mm::Recti16& InClampRect);

private:
	static inline const bdat::Sheet* BdatSheets[ui::BdatSheet_COUNT] = {};
	static inline fw::PointerMap ObjPointerMap;
	static inline mm::Vec2i16 SafeMargin = mm::Vec2i16::Zero;
	static inline float HUDScale = 0.85f;
	static inline bool bHUDScaleEnable = true;
	static inline uint32 ExpansionEnableBitmap = 0x1;
};

MM_NAMESPACE_END()
