#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/Vector.h"

MM_NAMESPACE(gf)

#define GF_MENU_MAP_CACHE_POS 1
#define GF_MENU_MAP_WINDOW_SIZE 3

struct GfMapArea
{
	uint32 ImageWidth;
	uint32 ImageHeight;
	uint32 GridWidth;
	uint32 GridHeight;
	uint16 BorderWidth;
	uint16 BorderHeight;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint8 ImageTable[];
};

struct GfMapAreaInfo
{
	char Name[32] = { '\0' };
	DirectX::XMFLOAT3 BoundsMin = DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f);
	DirectX::XMFLOAT3 BoundsMax = DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct GfMapInfo
{
	uint32 Magic;
	uint32 AreaCount;
	GfMapAreaInfo Areas[];
};

struct GfMenuMapAreaResource
{
	mm::Ref<fw::CommonResource> Resource;
	uint16 Priority = UINT16_MAX;
	uint16 ConditionId = 0;
	uint32 MapAreaId = 0;
	uint32 ConditionMapAreaIndex = 0;
	bool bCondition = false;
};

enum GfMenuMapIconType : uint32
{
	GfMenuMapIconType_MinimapEnemy,
	GfMenuMapIconType_MinimapNpc,
	GfMenuMapIconType_MinimapScenario,
	GfMenuMapIconType_MinimapObjective,
	GfMenuMapIconType_MinimapQuest,
	GfMenuMapIconType_SkipTravel,
	GfMenuMapIconType_Location,
	GfMenuMapIconType_Collection,
	GfMenuMapIconType_KizunaTalk,
	GfMenuMapIconType_Salvage,
	GfMenuMapIconType_Shop,
	GfMenuMapIconType_Objective,
	GfMenuMapIconType_Quest,
	GfMenuMapIconType_FieldSkill,
	GfMenuMapIconType_Player,
	GfMenuMapIconType_COUNT,
};

struct GfMenuMapIcon
{
	uint32 ImageIndex = 0;
	uint32 MapId = 0;
	bool bShopMinstrel = false;
	mm::Vec2i16 Offset = mm::Vec2i16::Zero;
	mm::Vec3 Position = mm::Vec3::Zero;
};

class GfMenuMapInfo : public GfSingleton<GfMenuMapInfo>
{
public:
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void LoadResources();
	static void SetCurrentMap(uint32 InMapId);
	static mm::Str128 GetMapInfoResourcePath(const char* InMapResourceName);
	static mm::Str128 GetMapAreaResourcePath(const char* InMapAreaName);
	static uint32 GetMapInfoIndex(const char* InMapResourceName);
	static uint32 GetMapAreaCount(uint32 InMapInfoIndex);
	static bool GetMapAreaInfo(uint32 InMapInfoIndex, uint32 InMapAreaIndex, GfMapAreaInfo& OutMapAreaInfo);
	static bool GetMapAreaInfo(uint32 InMapInfoIndex, const char* InMapAreaName, GfMapAreaInfo& OutMapAreaInfo);
	static bool GetCurMapAreaInfo(GfMapAreaInfo& OutMapAreaInfo);
	static const GfMapArea* GetCurMapArea();
	static uint32 GetCurMapAreaId();
	static bool GetMapAreaImageSize(mm::Vec2i16& OutSize);
	static bool GetMapAreaGridWindowPosition(mm::Vec2i16& OutWindowPosition);
	static bool GetMapImageName(uint32 InWindowX, uint32 InWindowY, mm::Str64& OutName);
	static bool GetMapImageOffset(mm::Vec2& OutOffset);
	static bool GetMapImageSize(mm::Vec2i16& OutSize);
	static bool GetMapImageBorder(mm::Vec2i16& OutBorder);
	static bool GetMapImageRatio(mm::Vec2& OutRatio);
	static bool GetIconList(GfMenuMapIconType InType, const mm::Vector<GfMenuMapIcon>*& OutIconList);
	static bool GetGmkIconType(gmk::Obj* InGmkObj, GfMenuMapIconType& OutIconType, uint32& OutImageIndex);
	static bool IsValid();
	static bool IsLoading();

	GfMenuMapInfo();
	virtual ~GfMenuMapInfo() override;

private:
	uint32 MapId = 0;
	uint32 MapInfoIndex = NO_INDEX;
	uint32 MapAreaIndex = NO_INDEX;
	uint32 PrevMapAreaIndex = NO_INDEX;
	mm::Vector<mm::Ref<fw::CommonResource>> MapInfoResources;
	mm::Vector<GfMenuMapAreaResource> MapAreaResources;
	mm::Vector<GfMenuMapIcon> Icons[GfMenuMapIconType_COUNT];
	mm::Vec2i16 GridPosition = mm::Vec2i16::Zero;
	mm::Vec2i16 ImageBorder = mm::Vec2i16::Zero;
	mm::Vec2i16 ImageSize = mm::Vec2i16::Zero;
	mm::Vec2 ImageOffset = mm::Vec2::Zero;
	mm::Vec2 ImageRatio = mm::Vec2::Zero;
#if GF_MENU_MAP_CACHE_POS
	mm::Vec3 AreaCachedPos = mm::Vec3::Zero;
	mm::Vec3 ImageCachedPos = mm::Vec3::Zero;
#endif
};

MM_NAMESPACE_END()
