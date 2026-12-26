#include "RouteNavi.h"

#include "Binary.h"
#include "ObjRoute.h"
#include "ObjRoutePoint.h"

gmk::RouteNavi::RouteNavi()
{
}

gmk::RouteNavi::~RouteNavi()
{
}

void gmk::RouteNavi::Create(const gmk::RouteNaviParams& InParams)
{
	Dispose();

	Params = InParams;
	AcceptanceRadius = InParams.AcceptanceRadius;
	AcceptanceHeight = InParams.AcceptanceHeight;
	GoalPointIndex = 1;

	gmk::AccParams AccParams;

	AccParams.SetId = InParams.RouteObjSetId;
	AccParams.Type = InParams.RouteObjType;
	AccParams.ObjIndex = InParams.RouteObjIndex;

	RouteAcc.Create(AccParams);

	if (IsValid())
	{
		InitReverse();
	}

	if (InParams.InitResult)
	{
		InitAtRandom(*InParams.InitResult);
	}
	else
	{
		UpdateFunc = &gmk::RouteNavi::SeqInit;
	}
}

void gmk::RouteNavi::Dispose()
{
	Params = gmk::RouteNaviParams();
	bReverse = false;
	GoalPointIndex = 0;
	CurveAngle = 0.0f;
	bValidGoalPoint = false;
	RouteAcc.Dispose();
}

void gmk::RouteNavi::Update(mm::Vec3 InPos)
{
	if (not IsValid())
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InPos);
}

void gmk::RouteNavi::InitReverse()
{
	const gmk::bin::ObjRoute& BinRoute = RouteAcc.GetObj<gmk::ObjRoute>()->GetBinData();

	if (BinRoute.Flags & (gmk::bin::RouteFlag_Forward | gmk::bin::RouteFlag_Backward))
	{
		bReverse = mm::ThreadRand::Float() > 0.5f;
	}
	else if (BinRoute.Flags & gmk::bin::RouteFlag_Forward)
	{
		bReverse = false;
	}
	else if (BinRoute.Flags & gmk::bin::RouteFlag_Backward)
	{
		bReverse = true;
	}
	else
	{
		bReverse = false;
	}
}

bool gmk::RouteNavi::Init(gmk::RouteInitResult& OutInitResult, uint32 InPointIndex, float InAlpha)
{
	if (not IsValid())
	{
		return false;
	}

	InPointIndex = ValidatePointIndex(bReverse, InPointIndex);

	if (IsRouteCurve(InPointIndex))
	{
		if (not GetPosDirOnCurve(OutInitResult.Pos, OutInitResult.Dir, InPointIndex, InAlpha))
		{
			return false;
		}
	}
	else
	{
		if (not GetPosDirOnLine(OutInitResult.Pos, OutInitResult.Dir, InPointIndex, InAlpha))
		{
			return false;
		}
	}

	GoalPointIndex = ValidatePointIndex(bReverse, InPointIndex);
	UpdateFunc = &gmk::RouteNavi::SeqInit;
	CurveSegmentIndex = mm::Math::Trunc(Params.CurveSegmentCount * InAlpha) + 1;

	return true;
}

bool gmk::RouteNavi::InitAtRandom(gmk::RouteInitResult& OutInitResult)
{
	if (not IsValid())
	{
		return false;
	}

	gmk::ObjRoute* Route = GetRoute();
	uint32 PointCount = Route->GetPointCount();

	if (PointCount < 2)
	{
		return false;
	}

	uint32 PointMin;
	uint32 PointMax;

	if (bReverse)
	{
		PointMin = 0;
		PointMax = PointCount - 1;
	}
	else
	{
		PointMin = 1;
		PointMax = PointCount;
	}

	uint32 PointIndex = mm::ThreadRand::IntExc(PointMin, PointMax);
	float Alpha = mm::ThreadRand::Float();

	if (not Route->IsClosed() and ((bReverse and PointIndex == 0) or (not bReverse and PointIndex == (PointCount - 1))))
	{
		Alpha = 0.0f;
	}

	return Init(OutInitResult, PointIndex, Alpha);
}

void gmk::RouteNavi::SetAcceptanceRadius(float InRadius)
{
	AcceptanceRadius = InRadius;
}

void gmk::RouteNavi::SetAcceptanceHeight(float InHeight)
{
	AcceptanceHeight = InHeight;
}

void gmk::RouteNavi::UpdateGoalPos()
{
	Update(GoalPosition);
}

void gmk::RouteNavi::UpdateGoalPointIndex()
{
	GoalPointIndex = ValidatePointIndex(bReverse, bReverse ? (GoalPointIndex - 1) : (GoalPointIndex + 1));
}

uint32 gmk::RouteNavi::ValidatePointIndex(bool& bOutReverse, int32 InIndex) const
{
	bOutReverse = bReverse;

	bool bClosed = GetRoute()->IsClosed();
	int32 PointCount = GetRoute()->GetPointCount();

	if (InIndex < 0)
	{
		if (bClosed)
		{
			InIndex = PointCount + (InIndex % PointCount);
		}
		else
		{
			InIndex = -(InIndex % PointCount);

			bOutReverse = false;
		}
	}

	if (InIndex >= PointCount)
	{
		if (bClosed)
		{
			return InIndex % PointCount;
		}

		InIndex = PointCount - 2;

		bOutReverse = true;
	}

	return InIndex;
}

bool gmk::RouteNavi::GetPosDirOnLine(mm::Vec3& OutPos, mm::Vec3& OutDir, uint32 InPointIndex, float InAlpha)
{
	gmk::ObjRoute* Route = GetRoute();

	if (not Route)
	{
		return false;
	}

	uint32 BeforePointIndex = ValidatePointIndex(bReverse, bReverse ? (InPointIndex + 1) : (InPointIndex - 1));
	gmk::ObjRoutePoint* BeforePoint = Route->GetPoint(BeforePointIndex);
	gmk::ObjRoutePoint* Point = Route->GetPoint(InPointIndex);

	if (not BeforePoint or not Point)
	{
		return false;
	}

	float SideOffset = GetSideOffset();
	mm::Vec3 BeforePointPos = BeforePoint->GetPointPos(SideOffset);
	mm::Vec3 PointPos = Point->GetPointPos(SideOffset);

	OutDir = PointPos - BeforePointPos;
	OutPos = BeforePointPos + (OutDir * InAlpha);

	return true;
}

bool gmk::RouteNavi::GetPosDirOnCurve(mm::Vec3& OutPos, mm::Vec3& OutDir, uint32 InPointIndex, float InAlpha)
{
	gmk::ObjRoute* Route = GetRoute();

	if (not Route)
	{
		return false;
	}

	uint32 BeforePointIndex = ValidatePointIndex(bReverse, bReverse ? (InPointIndex + 1) : (InPointIndex - 1));
	uint32 AfterPointIndex = ValidatePointIndex(bReverse, bReverse ? (InPointIndex - 1) : (InPointIndex + 1));
	gmk::ObjRoutePoint* BeforePoint = Route->GetPoint(BeforePointIndex);
	gmk::ObjRoutePoint* Point = Route->GetPoint(InPointIndex);
	gmk::ObjRoutePoint* AfterPoint = Route->GetPoint(AfterPointIndex);

	if (not BeforePoint or not Point or not AfterPoint)
	{
		return false;
	}

	float SideOffset = GetSideOffset();
	mm::Vec3 BeforePointPos = BeforePoint->GetPointPos(SideOffset);
	mm::Vec3 PointPos = Point->GetPointPos(SideOffset);
	mm::Vec3 AfterPointPos = AfterPoint->GetPointPos(SideOffset);
	mm::Vec3 BeforeVector = PointPos - BeforePointPos;
	mm::Vec3 AfterVector = AfterPointPos - PointPos;
	float BeforeDistance = mm::Vec3::Length(BeforeVector);
	float AfterDistance = mm::Vec3::Length(AfterVector);
	float BeforeCurveLength = mm::Math::Min(mm::Vec3::Length(BeforeVector) * 0.5f, Route->GetMaxCurveLength());
	float AfterCurveLength = mm::Math::Min(mm::Vec3::Length(AfterVector) * 0.5f, Route->GetMaxCurveLength());
	float BeforeCurveFactor = BeforeCurveLength / BeforeDistance;
	float AfterCurveFactor = AfterCurveLength / AfterDistance;

	mm::Vec3 CurveStartPos = (PointPos - (BeforeVector * BeforeCurveFactor)) + ((PointPos - (PointPos - (BeforeVector * BeforeCurveFactor))) * InAlpha);
	mm::Vec3 CurveEndPos = (PointPos + (((PointPos + (AfterVector * AfterCurveFactor)) - PointPos) * InAlpha));

	OutDir = CurveEndPos - CurveStartPos;
	OutPos = CurveStartPos + (OutDir * InAlpha);

	return true;
}

void gmk::RouteNavi::SeqInit(mm::Vec3 InPosition)
{
	if (not IsValid())
	{
		return;
	}

	if (IsRouteCurve(GoalPointIndex))
	{
		UpdateFunc = &gmk::RouteNavi::SeqUpdateOnCurve;
	}
	else
	{
		UpdateFunc = &gmk::RouteNavi::SeqUpdateOnLine;
	}

	UpdateFunc(this, InPosition);
}

void gmk::RouteNavi::SeqUpdateOnLine(mm::Vec3 InPosition)
{
	gmk::ObjRoute* Route = GetRoute();

	bValidGoalPoint = false;

	uint32 BeforePointIndex = ValidatePointIndex(bReverse, bReverse ? (GoalPointIndex + 1) : (GoalPointIndex - 1));
	gmk::ObjRoutePoint* BeforePoint = Route->GetPoint(BeforePointIndex);
	gmk::ObjRoutePoint* Point = Route->GetPoint(GoalPointIndex);

	if (not BeforePoint or not Point)
	{
		return;
	}

	CurveAngle = 0.0f;
	bValidGoalPoint = true;

	float SideOffset = GetSideOffset();
	mm::Vec3 PointPos = Point->GetPointPos(SideOffset);

	GoalPosition = PointPos;

	if (IsRouteCurve(GoalPointIndex))
	{
		mm::Vec3 BeforePointPos = BeforePoint->GetPointPos(SideOffset);
		mm::Vec3 BeforeVector = PointPos - BeforePointPos;
		float Distance = mm::Vec3::Length(BeforeVector);
		float CurveLength = mm::Math::Min(Distance * 0.5f, Route->GetMaxCurveLength());

		if (CurveLength > 0.0f)
		{
			GoalPosition = BeforePointPos + (mm::Vec3::Normalize(BeforeVector) * CurveLength);

			if (IsArrived(GoalPosition, InPosition))
			{
				CurveSegmentIndex = 0;
				UpdateFunc = &gmk::RouteNavi::SeqUpdateOnCurve;
			}
		}
	}
	else
	{
		if (IsArrived(GoalPosition, InPosition))
		{
			UpdateGoalPointIndex();
		}
	}
}

void gmk::RouteNavi::SeqUpdateOnCurve(mm::Vec3 InPosition)
{
	gmk::ObjRoute* Route = GetRoute();

	bValidGoalPoint = false;

	uint32 BeforePointIndex = ValidatePointIndex(bReverse, bReverse ? (GoalPointIndex + 1) : (GoalPointIndex - 1));
	uint32 AfterPointIndex = ValidatePointIndex(bReverse, bReverse ? (GoalPointIndex - 1) : (GoalPointIndex + 1));
	gmk::ObjRoutePoint* BeforePoint = Route->GetPoint(BeforePointIndex);
	gmk::ObjRoutePoint* Point = Route->GetPoint(GoalPointIndex);
	gmk::ObjRoutePoint* AfterPoint = Route->GetPoint(AfterPointIndex);

	if (not BeforePoint or not Point or not AfterPoint)
	{
		return;
	}

	bValidGoalPoint = true;

	float SideOffset = GetSideOffset();
	mm::Vec3 BeforePointPos = BeforePoint->GetPointPos(SideOffset);
	mm::Vec3 PointPos = Point->GetPointPos(SideOffset);
	mm::Vec3 AfterPointPos = AfterPoint->GetPointPos(SideOffset);
	mm::Vec3 BeforeVector = PointPos - BeforePointPos;
	mm::Vec3 AfterVector = AfterPointPos - PointPos;
	float BeforeDistance = mm::Vec3::Length(BeforeVector);
	float AfterDistance = mm::Vec3::Length(AfterVector);
	float BeforeCurveLength = mm::Math::Min(BeforeDistance * 0.5f, Route->GetMaxCurveLength());
	float AfterCurveLength = mm::Math::Min(AfterDistance * 0.5f, Route->GetMaxCurveLength());
	float BeforeCurveFactor = BeforeCurveLength / BeforeDistance;
	float AfterCurveFactor = AfterCurveLength / AfterDistance;

	if (CurveSegmentIndex != 0)
	{
		CurveAngle = mm::Math::ACos(mm::Vec3::Dot(BeforeVector, AfterVector) / (BeforeDistance * AfterDistance));

		if ((BeforeVector.Z * AfterVector.X) - (BeforeVector.X * AfterVector.Z) <= 0.0f)
		{
			CurveAngle = -CurveAngle;
		}
	}
	else
	{
		CurveAngle = 0.0f;
	}

	float Alpha = GetCurveAlpha();
	mm::Vec3 CurveStartPos = (PointPos - (BeforeVector * BeforeCurveFactor)) + ((PointPos - (PointPos - (BeforeVector * BeforeCurveFactor))) * Alpha);
	mm::Vec3 CurveEndPos = (PointPos + (((PointPos + (AfterVector * AfterCurveFactor)) - PointPos) * Alpha));

	GoalPosition = CurveStartPos + ((CurveEndPos - CurveStartPos) * Alpha);

	if (IsArrived(GoalPosition, InPosition))
	{
		CurveSegmentIndex++;

		if (CurveSegmentIndex >= Params.CurveSegmentCount)
		{
			UpdateGoalPointIndex();

			CurveSegmentIndex = 0;

			if (not IsRouteCurve(GoalPointIndex))
			{
				UpdateFunc = &gmk::RouteNavi::SeqUpdateOnLine;
			}
		}
	}
}

gmk::ObjRoute* gmk::RouteNavi::GetRoute() const
{
	return RouteAcc.GetObj<gmk::ObjRoute>();
}

float gmk::RouteNavi::GetSideOffset() const
{
	gmk::ObjRoute* Route = GetRoute();

	if (not Route)
	{
		return 0.0f;
	}

	float SideOffset = 0.0f;

	switch (Route->GetBinData().Shape)
	{
		case gmk::bin::RouteShape_Both:
		{
			SideOffset = Params.SideOffset;

			break;
		}
		case gmk::bin::RouteShape_Left:
		{
			SideOffset = Params.SideOffset;

			if (SideOffset <= 0.0f)
			{
				SideOffset = -SideOffset;
			}

			if (bReverse)
			{
				SideOffset = -SideOffset;
			}

			break;
		}
		case gmk::bin::RouteShape_Right:
		{
			SideOffset = Params.SideOffset;

			if (SideOffset > 0.0f)
			{
				SideOffset = -SideOffset;
			}

			if (bReverse)
			{
				SideOffset = -SideOffset;
			}

			break;
		}
	}

	return SideOffset;
}

uint32 gmk::RouteNavi::GetGoalPointIndex() const
{
	return GoalPointIndex;
}

mm::Vec3 gmk::RouteNavi::GetGoalPosition() const
{
	return GoalPosition;
}

float gmk::RouteNavi::GetCurveAlpha() const
{
	return mm::Math::FDiv(CurveSegmentIndex, Params.CurveSegmentCount);
}

float gmk::RouteNavi::GetCurveAngle() const
{
	return CurveAngle;
}

bool gmk::RouteNavi::IsRouteCurve(uint32 InPointIndex) const
{
	gmk::ObjRoute* Route = GetRoute();
	uint32 PointCount = Route->GetPointCount();

	if (gmk::ObjRoutePoint* Point = Route->GetPoint(GoalPointIndex))
	{
		if (Point->GetBinData().Flags & gmk::bin::RoutePointFlag_NoCurve)
		{
			return false;
		}
	}

	if (Route->GetMaxCurveLength() <= 0.0f)
	{
		return false;
	}

	if (PointCount < 3)
	{
		return false;
	}

	return Route->IsClosed() or not mm::OneOf(InPointIndex, 0, PointCount - 1);
}

bool gmk::RouteNavi::IsArrived(const mm::Vec3& InPos1, const mm::Vec3 InPos2) const
{
	return (InPos1.Y - InPos2.Y) <= AcceptanceHeight and mm::Vec3::DistanceSqrXZ(InPos1, InPos2) <= mm::Math::Sqr(AcceptanceRadius);
}

bool gmk::RouteNavi::IsValid() const
{
	if (not Params.RouteObjSetId)
	{
		return false;
	}

	if (not Params.CurveSegmentCount)
	{
		return false;
	}

	bool bIsRoute = false;

	switch (Params.RouteObjType)
	{
		case gmk::Type_RoutedEnemy:
		case gmk::Type_RoutedNpc:
		case gmk::Type_RoutedMapObj:
		case gmk::Type_RoutedMob:
		case gmk::Type_Route:
			bIsRoute = true;
			break;
	}

	if (not bIsRoute)
	{
		return false;
	}

	if (not RouteAcc.IsValid())
	{
		return false;
	}

	return true;
}

bool gmk::RouteNavi::IsValidGoalPoint() const
{
	return bValidGoalPoint;
}

bool gmk::RouteNavi::IsReverse() const
{
	return bReverse;
}
