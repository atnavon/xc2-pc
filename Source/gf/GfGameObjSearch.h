#pragma once

#include "gf.h"

#include "GfObjCommon.h"
#include "GfSingleton.h"

#include "fw/Transform.h"

#include "mm/Counter.h"
#include "mm/InlineList.h"
#include "mm/InlinePool.h"

MM_NAMESPACE(gf)

MM_HANDLE_TYPE(GfObjSearchHandle, uint32, 0, uint32 Index : 6, uint32 Counter : 26, );

struct GfGameObjSearchResult
{
	GfObjHandle ObjHandle;
	mm::Vec3 Vector;
	float Distance;
	float Angle;
	float ViewAngle;
	bool bVisible;
};

using GfGameObjResultList = mm::InlineList<GfGameObjSearchResult*, 256>;

enum GfGameObjSearchCondFlag : uint8
{
	GfGameObjSearchCondFlag_Radius,
	GfGameObjSearchCondFlag_Height,
	GfGameObjSearchCondFlag_Angle,
	GfGameObjSearchCondFlag_Visible,
	GfGameObjSearchCondFlag_COUNT,
};

MM_ENUM_BITMAP(GfGameObjSearchCondFlag, GfGameObjSearchCondFlags);

enum GfGameObjSearchCondMode : uint8
{
	GfGameObjSearchCondMode_Or,
	GfGameObjSearchCondMode_And,
};

struct GfGameObjSearchParams
{
	GfGameObjSearchCondFlags CondFlags;
	GfGameObjSearchCondMode CondMode = GfGameObjSearchCondMode_And;
	uint32 ObjTypeBitmap = 0;
	fw::Transform Transform;
	float MaxUpper = 0.0f;
	float MaxLower = 0.0f;
	float MaxAngle = 0.0f;
	float MaxRadius = 0.0f;
	GfObjHandle ObjHandle;
	GfObjHandle ExcludeObjHandle;
	mm::Ref<fw::ReferenceFrame> Frame;
};

struct GfGameObjSearchInfo
{
	GfGameObjSearchParams Params;
	GfObjSearchHandle Handle;
	GfGameObjResultList* Results = nullptr;
	bool bDisable = false;
};

struct GfGameObjSearchPoint
{
	const mm::Vec3* Position;
	const mm::Quat* Rotation;
	GfObjHandle ObjHandle;
	float ViewAngle;
	float Offset;
};

struct GfGameObjFilterResult
{
	mm::Vec3 Vector = mm::Vec3::Zero;
	float Angle = FLT_MAX;
	bool bVisible = false;
};

class GfGameObjSearch : public GfSingleton<GfGameObjSearch>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static GfObjSearchHandle CreateSearch(const GfGameObjSearchParams& InParams);
	static void DestroySearch(GfObjSearchHandle InSearchHandle);
	static void EnableSearch(GfObjSearchHandle InSearchHandle, bool bInEnable);
	static bool IsSearchEnable(GfObjSearchHandle InSearchHandle);
	static GfGameObjSearchInfo* GetInfo(GfObjSearchHandle InSearchHandle);
	static const GfGameObjResultList* GetResults(GfObjSearchHandle InSearchHandle);

	GfGameObjSearch();
	virtual ~GfGameObjSearch() override;
	void UpdateSearch(GfObjSearchHandle InSearchHandle);
	void DestroyResults(GfGameObjResultList* InResults);
	bool FilterPoint(GfGameObjFilterResult& InResult, GfGameObjSearchInfo* InSearchInfo, const GfGameObjSearchPoint& InTargetPoint, const GfGameObjSearchPoint& InSourcePoint);
	float GetViewAngle(const mm::Vec3& InPosition);
	float GetAngle(const mm::Vec3& InPosition, const mm::Vec3& InCameraPos, const mm::Quat& InViewRotation);

private:
	static constexpr uint32 FIRST_OBJ_TYPE = GfObjType_Driver;
	static constexpr uint32 LAST_OBJ_TYPE = GfObjType_FieldObj;
	static constexpr uint32 OBJ_TYPE_COUNT = LAST_OBJ_TYPE - FIRST_OBJ_TYPE + 1;

	mm::InlinePool<GfGameObjSearchInfo, 64, 0> InfoPool;
	mm::InlinePool<GfGameObjSearchResult, 1024, 0> ResultPool;
	mm::InlineList<GfObjSearchHandle, 64> ActiveHandles;
	mm::FixedCounter<uint32, 1, 0x3FFFFFF> HandleCounter;
	uint32 PointCacheCount[OBJ_TYPE_COUNT];
	GfGameObjSearchPoint PointCache[OBJ_TYPE_COUNT][1024];
};

MM_NAMESPACE_END()
