#pragma once

#include "gf.h"

#include "GfGmkLocatorAtlas.h"
#include "GfMenuObj.h"
#include "GfMenuSequence.h"

#include "mm/FixedArray.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfWorldMapIconType : uint32
{
	GfWorldMapIconType_SkipTravel,
	GfWorldMapIconType_Location,
	GfWorldMapIconType_Collection,
	GfWorldMapIconType_KizunaTalk,
	GfWorldMapIconType_Salvage,
	GfWorldMapIconType_Shop,
	GfWorldMapIconType_Objective,
	GfWorldMapIconType_Quest,
	GfWorldMapIconType_FieldSkill,
	GfWorldMapIconType_Player,
	GfWorldMapIconType_COUNT,
};

UI_EVENT1(GfMenuObjEvent_WorldMapClose, 34, bool, bTerm);
UI_EVENT1(GfMenuObjEvent_WorldMapSelect, 257, int32, Value);
UI_EVENT(GfMenuObjEvent_WorldMapDisp, 259);
UI_EVENT(GfMenuObjEvent_WorldMapHide, 260);

class GfMenuObjWorldMap : public GfMenuObj
{
public:
	static bool IsDisplayMap(uint32 InMapId);
	static bool IsEnterMap(uint32 InMapId);
	static bool IsEnableJump(const GfMenuZoneMapInfo& InPointInfo);
	static bool CheckMapCondition(uint32 InMapId, mm::Vec2i16* OutPosition);
	static void SetWorldMapObjPosition(ui::ObjAcc InObjLayAcc, uint32 InMapId);
	static mm::Col3 GetShopIconColor(bool bInMinstrel);
	static ui::ControlHandle ControlGroupReturn(ui::SelectObjList* InSelectObjList, uint32 InCount);
	static ui::ControlHandle ControlGroupUp(ui::SelectObjList* InSelectObjList, uint32 InCount, bool bInFast);

	explicit GfMenuObjWorldMap(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjWorldMap() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;
	void LoadTexture();
	void ClearTexture();
	void DeleteMapImage();
	void SetupMapList();
	void SetupZoneList();
	void SetupWorldMap(ui::ObjAcc InWorldMapLayAcc);
	void SetupMapSelect(ui::ObjAcc InMapSelectLayAcc);
	void SetupZoneSelect(ui::ObjAcc InZoneSelectLayAcc);
	void SetupPointSelect(ui::ObjAcc InPointSelectLayAcc);
	void SetupIconTable(ui::ObjAcc InMainLayAcc);
	void RefreshMapSelect(ui::ObjAcc InMapSelectLayAcc, uint32 InIndex);
	void RefreshZoneSelect(ui::ObjAcc InZoneSelectLayAcc, uint32 InIndex);
	void RefreshPointSelect(ui::ObjAcc InPointSelectLayAcc, uint32 InPointId);
	void RefreshPointText(ui::ObjAcc InPointSelectLayAcc);
	void RefreshIconFilter(ui::ObjAcc InIconFilterLayAcc);
	ui::ObjHandle RefreshZoneMap(uint32 InPointIndex);
	ui::ObjHandle AddIcon(ui::ObjAcc InMainLayAcc, GfWorldMapIconType InType, const mm::Vec2i16& InPosition, uint32 InImageIndex);
	void UpdateDispIcon(bool bInAlphaMode);
	bool SeqTextureDelete();
	bool SeqTextureDeleteWait();
	bool SeqTextureLoad();
	bool SeqTextureLoadWait();
	bool SeqTextureDraw();
	bool SeqGimmick();
	bool SeqNext();
	uint32 GetMapAreaId();
	uint32 GetTotalFieldSkillLevel(uint32 InFieldSkillId) const;

private:
	bool bFadeOut = true;
	bool bZoneGroupMode = false;
	bool bZoneImageCreated = false;
	bool bCurrentZone = false;
	float ZoneZoom = 1.0f;
	uint32 DirectOpenType = 0;
	uint32 IconFilterBitmap = 0;
	uint32 ZoneImageMapAreaId = 0;
	mm::Vec2i16 ZoneImageCenter = mm::Vec2i16::Zero;
	mm::Vec2 ZoneImageScale = mm::Vec2::Zero;
	mm::Vec2 ZoneCenter = mm::Vec2::Zero;
	mm::Vec3 ZoneBoundsMin = mm::Vec3::Zero;
	mm::Vec3 ZoneBoundsMax = mm::Vec3::Zero;
	mm::Str32 ZoneImageObjName;
	uint32 ZoneImageObjNameHash = 0;
	const bdat::Sheet* LandmarkGmkSheet = nullptr;
	ui::ObjHandle PointSelectAnimObjHandle;
	mm::Ref<ui::ControlCursorSelect> IconFilterCursor;
	mm::Ref<ui::ControlFrame> ZoneFrame;
	mm::Ref<ui::SelectObjList> MapObjList;
	mm::Ref<ui::SelectObjList> ZoneObjList;
	mm::Ref<ui::SelectObjList> PointObjList;
	mm::Ref<ui::SelectObjList> IconFilterObjList;
	mm::Ref<ui::SelectObjList> IconObjList;
	mm::Ref<GfMenuIdList> MapList;
	mm::Ref<GfMenuZoneMapList> ZoneList;
	mm::Ref<GfMenuZoneMapList> PointList;
	mm::Ref<GfMenuZoneMapList> LandmarkPointList;
	mm::Ref<GfMenuZoneMapList> FieldSkillPointList;
	mm::Ref<GfMenuFieldSkillList> FieldSkillList;
	mm::Ref<GfMenuCallContext> MapJumpDialogCallContext;
	mm::FixedArray<ui::ObjHandle> MapJumpIconImgList;
	GfMenuSequence<GfMenuObjWorldMap, 8> Sequence;
	mm::InlineVector<ui::ObjHandle, 256> IconTables[GfWorldMapIconType_COUNT];
	GfGmkLocatorAtlasParams SavedLocatorAtlasParams;
	GfBladeIdList FieldSkillBladeIds;

	class MainListener : public GfMenuObjListener<GfMenuObjWorldMap>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class WorldListener : public GfMenuObjListener<GfMenuObjWorldMap>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class WorldMapListener : public GfMenuObjListener<GfMenuObjWorldMap>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class MapSelectListener : public GfMenuObjListener<GfMenuObjWorldMap>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bReturn = false;
	};

	class ZoneSelectListener : public GfMenuObjListener<GfMenuObjWorldMap>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bReturn = false;
	};

	class PointSelectListener : public GfMenuObjListener<GfMenuObjWorldMap>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
		void EnablePointInput(ui::ObjAcc InPointSelectLayAcc);

		bool bSelect = false;
		bool bOpenAnimationPending = false;
	};

	class ZoneMapListener : public GfMenuObjListener<GfMenuObjWorldMap>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bFirstSelect = false;
	};

	class IconFilterListener : public GfMenuObjListener<GfMenuObjWorldMap>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
