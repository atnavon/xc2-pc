#include "GfGameObjSearch.h"

#include "GfGameObjManager.h"
#include "GfGameVisible.h"
#include "GfInfo.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"

#include "fw/ReferenceFrame.h"

void GfGameObjSearch::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (uint32 i = 0; i < mm::CountOf(This->PointCacheCount); ++i)
	{
		This->PointCacheCount[i] = NO_INDEX;
	}

	for (GfObjSearchHandle SearchHandle : This->ActiveHandles)
	{
		This->UpdateSearch(SearchHandle);
	}
}

GfObjSearchHandle GfGameObjSearch::CreateSearch(const GfGameObjSearchParams& InParams)
{
	GfGameObjSearchInfo* SearchInfo = This->InfoPool.Allocate();

	SearchInfo->Params = InParams;
	SearchInfo->Handle.Index = This->InfoPool.GetIndex(SearchInfo);
	SearchInfo->Handle.Counter = This->HandleCounter.Next();
	SearchInfo->Results = mm::New<GfGameObjResultList>(MM_TAG_ALLOC(GfMem_Program));

	This->ActiveHandles.Add(SearchInfo->Handle);

	return SearchInfo->Handle;
}

void GfGameObjSearch::DestroySearch(GfObjSearchHandle InSearchHandle)
{
	GfGameObjSearchInfo* SearchInfo = This->InfoPool.GetItem(InSearchHandle.Index);

	This->DestroyResults(SearchInfo->Results);

	mm::Delete(GfMem_Program, SearchInfo->Results);

	This->InfoPool.Free(SearchInfo);
	This->ActiveHandles.Remove(InSearchHandle);
}

void GfGameObjSearch::EnableSearch(GfObjSearchHandle InSearchHandle, bool bInEnable)
{
	if (not InSearchHandle)
	{
		return;
	}

	GfGameObjSearchInfo* SearchInfo = This->InfoPool.GetItem(InSearchHandle.Index);

	MM_ASSERT(SearchInfo->Handle == InSearchHandle);

	SearchInfo->bDisable = not bInEnable;
}

bool GfGameObjSearch::IsSearchEnable(GfObjSearchHandle InSearchHandle)
{
	if (not InSearchHandle)
	{
		return false;
	}

	GfGameObjSearchInfo* SearchInfo = This->InfoPool.GetItem(InSearchHandle.Index);

	MM_ASSERT(SearchInfo->Handle == InSearchHandle);

	return not SearchInfo->bDisable;
}

GfGameObjSearchInfo* GfGameObjSearch::GetInfo(GfObjSearchHandle InSearchHandle)
{
	if (not InSearchHandle)
	{
		return nullptr;
	}

	GfGameObjSearchInfo* SearchInfo = This->InfoPool.GetItem(InSearchHandle.Index);

	MM_ASSERT(SearchInfo->Handle == InSearchHandle);

	return SearchInfo;
}

const GfGameObjResultList* GfGameObjSearch::GetResults(GfObjSearchHandle InSearchHandle)
{
	MM_ASSERT(InSearchHandle);

	return GetInfo(InSearchHandle)->Results;
}

GfGameObjSearch::GfGameObjSearch()
{
}

GfGameObjSearch::~GfGameObjSearch()
{
	for (GfObjSearchHandle SearchHandle : ActiveHandles)
	{
		GfGameObjSearchInfo* SearchInfo = InfoPool.GetItem(SearchHandle.Index);

		DestroyResults(SearchInfo->Results);

		mm::Delete(GfMem_Program, SearchInfo->Results);
	}
}

void GfGameObjSearch::UpdateSearch(GfObjSearchHandle InSearchHandle)
{
	GfGameObjSearchInfo* SearchInfo = InfoPool.GetItem(InSearchHandle.Index);

	DestroyResults(SearchInfo->Results);

	if (SearchInfo->bDisable)
	{
		return;
	}

	GfGameObjSearchPoint SourcePoint;

	if (SearchInfo->Params.Frame)
	{
		SearchInfo->Params.Transform = SearchInfo->Params.Frame->GetWorldTransform();
	}

	SourcePoint.ObjHandle = SearchInfo->Params.ObjHandle;
	SourcePoint.Offset = 0.0f;

	if (SourcePoint.ObjHandle)
	{
		GfObj* Obj = GfObjUtil::GetObj(SourcePoint.ObjHandle);

		if (not Obj)
		{
			return;
		}

		GfObjAcc ObjAcc(Obj);

		SourcePoint.Position = &ObjAcc.GetWorldTransformNoSync().Position;
		SourcePoint.Rotation = &ObjAcc.GetWorldTransformNoSync().Rotation;
	}
	else
	{
		SourcePoint.Position = &SearchInfo->Params.Transform.Position;
		SourcePoint.Rotation = &SearchInfo->Params.Transform.Rotation;
	}

	for (uint32 i = 0; i < OBJ_TYPE_COUNT; ++i)
	{
		GfObjType ObjType = GfObjType(FIRST_OBJ_TYPE + i);

		if (mm::Bit::Test(SearchInfo->Params.ObjTypeBitmap, ObjType))
		{
			const GfGameObjList* ObjList = GfGameObjManager::GetObjList(ObjType);

			if (not ObjList->IsEmpty())
			{
				if (PointCacheCount[i] == NO_INDEX)
				{
					PointCacheCount[i] = 0;

					for (GfObjHandle ObjHandle : *ObjList)
					{
						GfGameObjSearchPoint& Point = PointCache[i][PointCacheCount[i]++];
						GfObjAcc ObjAcc(ObjHandle);

						Point.ObjHandle = ObjHandle;
						Point.Position = &ObjAcc.GetWorldTransform().Position;
						Point.Rotation = &ObjAcc.GetWorldTransform().Rotation;
						Point.ViewAngle = GetViewAngle(*Point.Position);
						Point.Offset = ObjAcc.GetTargetSearchOffset();
					}
				}

				for (uint32 j = 0; j < PointCacheCount[i]; ++j)
				{
					const GfGameObjSearchPoint& TargetPoint = PointCache[i][j];
					GfGameObjFilterResult FilterResult;

					if (SearchInfo->Params.ExcludeObjHandle != TargetPoint.ObjHandle
						and FilterPoint(FilterResult, SearchInfo, TargetPoint, SourcePoint)
						and not SearchInfo->Results->IsFull())
					{
						GfGameObjSearchResult* SearchResult = ResultPool.Allocate();

						SearchResult->ObjHandle = TargetPoint.ObjHandle;
						SearchResult->Vector = FilterResult.Vector;
						SearchResult->Distance = mm::Vec3::Length(FilterResult.Vector);
						SearchResult->ViewAngle = TargetPoint.ViewAngle;
						SearchResult->bVisible = FilterResult.bVisible;

						if (FilterResult.Angle != FLT_MAX)
						{
							SearchResult->Angle = FilterResult.Angle;
						}
						else
						{
							SearchResult->Angle = GetAngle(*TargetPoint.Position, *SourcePoint.Position, *SourcePoint.Rotation);
						}

						SearchInfo->Results->InsertWhere([Distance = SearchResult->Distance](const GfGameObjSearchResult* IterResult)
						{
							return Distance < IterResult->Distance;
						}, SearchResult);
					}
				}
			}
		}
	}
}

void GfGameObjSearch::DestroyResults(GfGameObjResultList* InResults)
{
	for (GfGameObjSearchResult* Result : *InResults)
	{
		ResultPool.Free(Result);
	}

	InResults->Clear();
}

bool GfGameObjSearch::FilterPoint(GfGameObjFilterResult& InResult, GfGameObjSearchInfo* InSearchInfo, const GfGameObjSearchPoint& InTargetPoint, const GfGameObjSearchPoint& InSourcePoint)
{
	InResult.Vector = *InTargetPoint.Position - *InSourcePoint.Position;
	InResult.bVisible = GfGameVisible::IsVisible(InTargetPoint.ObjHandle);

	if (InSearchInfo->Params.CondFlags.Test(GfGameObjSearchCondFlag_Visible))
	{
		if (InResult.bVisible)
		{
			if (InSearchInfo->Params.CondMode == GfGameObjSearchCondMode_Or)
			{
				return true;
			}
		}
		else
		{
			if (InSearchInfo->Params.CondMode == GfGameObjSearchCondMode_And)
			{
				return false;
			}
		}
	}

	if (InSearchInfo->Params.CondFlags.Test(GfGameObjSearchCondFlag_Radius))
	{
		if (mm::Vec3::LengthSqrXZ(InResult.Vector) < mm::Math::Sqr(InSearchInfo->Params.MaxRadius + InTargetPoint.Offset))
		{
			if (InSearchInfo->Params.CondMode == GfGameObjSearchCondMode_Or)
			{
				return true;
			}
		}
		else
		{
			if (InSearchInfo->Params.CondMode == GfGameObjSearchCondMode_And)
			{
				return false;
			}
		}
	}

	if (InSearchInfo->Params.CondFlags.Test(GfGameObjSearchCondFlag_Height))
	{
		if (mm::Math::IsWithin(InResult.Vector.Y, -InSearchInfo->Params.MaxLower, InSearchInfo->Params.MaxUpper))
		{
			if (InSearchInfo->Params.CondMode == GfGameObjSearchCondMode_Or)
			{
				return true;
			}
		}
		else
		{
			if (InSearchInfo->Params.CondMode == GfGameObjSearchCondMode_And)
			{
				return false;
			}
		}
	}

	if (InSearchInfo->Params.CondFlags.Test(GfGameObjSearchCondFlag_Angle))
	{
		InResult.Angle = GetAngle(*InTargetPoint.Position, *InSourcePoint.Position, *InSourcePoint.Rotation);

		if (mm::Math::Abs(InResult.Angle) <= InSearchInfo->Params.MaxAngle)
		{
			if (InSearchInfo->Params.CondMode == GfGameObjSearchCondMode_Or)
			{
				return true;
			}
		}
		else
		{
			if (InSearchInfo->Params.CondMode == GfGameObjSearchCondMode_And)
			{
				return false;
			}
		}
	}

	if (InSearchInfo->Params.CondMode == GfGameObjSearchCondMode_Or)
	{
		return false;
	}
	else
	{
		return true;
	}
}

float GfGameObjSearch::GetViewAngle(const mm::Vec3& InPosition)
{
	mm::Vec3 Dir = mm::Vec3::NormalizeXZ(mm::Mat44::TransformPos(GfInfo::GetViewMatrix(), InPosition));

	if (mm::Vec3::IsNearlyZero(Dir))
	{
		return 0.0f;
	}

	float Angle = mm::Vec3::Angle(-Dir, mm::Vec3::UnitZ);

	if (Dir.X >= 0.0f)
	{
		Angle = -Angle;
	}

	return mm::Math::RadToDeg(Angle);
}

float GfGameObjSearch::GetAngle(const mm::Vec3& InPosition, const mm::Vec3& InCameraPos, const mm::Quat& InViewRotation)
{
	mm::Vec3 Dir = mm::Vec3::NormalizeXZ(mm::Quat::InverseRotate(InViewRotation, InPosition - InCameraPos));

	if (mm::Vec3::IsNearlyZero(Dir))
	{
		return 0.0f;
	}

	float Angle = mm::Vec3::Angle(Dir, mm::Vec3::UnitZ);

	if (Dir.X < 0.0f)
	{
		Angle = -Angle;
	}

	return mm::Math::RadToDeg(Angle);
}
