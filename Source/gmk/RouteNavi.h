#pragma once

#include "gmk.h"

#include "Acc.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

struct RouteInitResult
{
	mm::Vec3 Pos;
	mm::Vec3 Dir;
};

struct RouteNaviParams
{
	uint32 RouteObjSetId = 0;
	gmk::Type RouteObjType = gmk::Type_COUNT;
	uint32 RouteObjIndex = 0;
	float AcceptanceRadius = 1.0f;
	float AcceptanceHeight = 2.0f;
	float SideOffset = 0.0f;
	uint32 CurveSegmentCount = 16;
	gmk::RouteInitResult* InitResult = nullptr;
};

class RouteNavi
{
public:
	RouteNavi();
	~RouteNavi();
	void Create(const gmk::RouteNaviParams& InParams);
	void Dispose();
	void Update(mm::Vec3 InPos);
	void InitReverse();
	bool Init(gmk::RouteInitResult& OutInitResult, uint32 InPointIndex, float InAlpha);
	bool InitAtRandom(gmk::RouteInitResult& OutInitResult);
	void SetAcceptanceRadius(float InRadius);
	void SetAcceptanceHeight(float InHeight);
	void UpdateGoalPos();
	void UpdateGoalPointIndex();
	uint32 ValidatePointIndex(bool& bOutReverse, int32 InIndex) const;
	bool GetPosDirOnLine(mm::Vec3& OutPos, mm::Vec3& OutDir, uint32 InPointIndex, float InAlpha);
	bool GetPosDirOnCurve(mm::Vec3& OutPos, mm::Vec3& OutDir, uint32 InPointIndex, float InAlpha);
	void SeqInit(mm::Vec3 InPosition);
	void SeqUpdateOnLine(mm::Vec3 InPosition);
	void SeqUpdateOnCurve(mm::Vec3 InPosition);
	gmk::ObjRoute* GetRoute() const;
	float GetSideOffset() const;
	uint32 GetGoalPointIndex() const;
	mm::Vec3 GetGoalPosition() const;
	float GetCurveAlpha() const;
	float GetCurveAngle() const;
	bool IsRouteCurve(uint32 InPointIndex) const;
	bool IsArrived(const mm::Vec3& InPos1, const mm::Vec3 InPos2) const;
	bool IsValid() const;
	bool IsValidGoalPoint() const;
	bool IsReverse() const;

private:
	gmk::RouteNaviParams Params;
	gmk::Acc RouteAcc;
	float AcceptanceRadius = 0.0f;
	float AcceptanceHeight = 0.0f;
	uint32 GoalPointIndex = 1;
	uint32 CurveSegmentIndex = 0;
	float CurveAngle = 0.0f;
	bool bReverse = false;
	bool bValidGoalPoint = false;
	mm::Vec3 GoalPosition = mm::Vec3::Zero;
	mm::MemberFunction<void(gmk::RouteNavi::*)(mm::Vec3)> UpdateFunc;
};

MM_NAMESPACE_END()
