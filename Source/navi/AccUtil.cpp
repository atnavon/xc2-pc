#include "AccUtil.h"

#include "Binary.h"
#include "Manager.h"
#include "ResourceManager.h"
#include "Util.h"
#include "UtilConnect.h"
#include "UtilQuery.h"

navi::AccUtil::AccUtil()
{
	Manager = navi::Manager::GetPtr();
}

void navi::AccUtil::SetIgnoreAvoidPolis(bool bInEnable)
{
	bIgnoreAvoidPolis = bInEnable;
}

bool navi::AccUtil::IsReadCheck(const mm::Vec3& InPos)
{
	navi::ResourceManager& ResourceManager = Manager->GetResourceManager();

	if (not ResourceManager.IsActive())
	{
		return true;
	}

	const navi::ReadInfo* ReadInfo = ResourceManager.GetReadInfo();

	mm::Vec2 Pos2D = mm::Vec2(InPos);

	if (not mm::Vec2::IsWithin(Pos2D, ReadInfo->BoundsMin, ReadInfo->BoundsMax))
	{
		return false;
	}

	mm::Vec2i16 ReadGridPos((Pos2D - ReadInfo->BoundsMin) * ReadInfo->TileSizeRcp);

	return mm::Vec2i16::IsWithin(ReadGridPos, mm::Vec2i16::Zero, mm::Vec2i16(navi::TILE_READ_GRID_MAX - 1));
}

bool navi::AccUtil::IsReadRange(const mm::Vec3& InPos)
{
	navi::ResourceManager& ResourceManager = Manager->GetResourceManager();

	if (not ResourceManager.IsActive())
	{
		return true;
	}

	const navi::ReadInfo* ReadInfo = ResourceManager.GetReadInfo();

	return mm::Vec2::IsWithin(mm::Vec2(InPos), ReadInfo->BoundsMin, ReadInfo->BoundsMax);
}

bool navi::AccUtil::QueryPoint(mm::Vec3& OutPos, const mm::Vec3& InPos, float InUp, float InDown, uint32 InLodIndex)
{
	return QueryRange(OutPos, InPos, 0.01f, InUp, InDown, InLodIndex);
}

bool navi::AccUtil::QueryRange(mm::Vec3& OutPos, const mm::Vec3& InPos, float InRadius, float InUp, float InDown, uint32 InLodIndex)
{
	const navi::World* World = Manager->GetResourceManager().GetWorld(InLodIndex);
	navi::CalcInfo* CalcInfo = Manager->GetResourceManager().GetCalcInfo();

	navi::QueryResult QueryResult;

	navi::InitQueryResult(QueryResult, InPos, InUp, InDown, InRadius, 0.0f);

	navi::UtilQuery QueryUtil(World, CalcInfo);

	if (bIgnoreAvoidPolis)
	{
		QueryUtil.SetAllowFlags(false, navi::bin::PoliFlag_Avoid);
	}

	if (not QueryUtil.TestPointRadius(&QueryResult))
	{
		return false;
	}

	OutPos = QueryResult.ResultPos;

	return true;
}

navi::PathResult navi::AccUtil::TestPath(const mm::Vec3& InPos0, float InUp0, float InDown0, float InRadius0, float InSearchRadius0, const mm::Vec3& InPos1, float InUp1, float InDown1, float InRadius1, float InSearchRadius1, uint32 InLodIndex)
{
	const navi::World* World = Manager->GetResourceManager().GetWorld(InLodIndex);
	navi::CalcInfo* CalcInfo = Manager->GetResourceManager().GetCalcInfo();

	navi::QueryResult QueryResult;

	navi::InitQueryResult(QueryResult, InPos0, InUp0, InDown0, InRadius0, InSearchRadius0);

	navi::UtilQuery QueryUtil(World, CalcInfo);

	if (bIgnoreAvoidPolis)
	{
		QueryUtil.SetAllowFlags(false, navi::bin::PoliFlag_Avoid);
	}

	if (not QueryUtil.TestPointRadius(&QueryResult))
	{
		return navi::PathResult_InvalidStart;
	}

	navi::Poli StartPoli = QueryResult.Poli;

	navi::InitQueryResult(QueryResult, InPos1, InUp1, InDown1, InRadius1, InSearchRadius1);

	if (not QueryUtil.TestPointRadius(&QueryResult))
	{
		return navi::PathResult_InvalidEnd;
	}

	navi::Poli EndPoli = QueryResult.Poli;

	if (not World->Connect.BinTileIndices)
	{
		return navi::PathResult_Valid;
	}

	if (StartPoli == EndPoli)
	{
		return navi::PathResult_Valid;
	}

	if (navi::Util::GetGlobalGroupId(World, StartPoli, false, false) != navi::Util::GetGlobalGroupId(World, EndPoli, false, false))
	{
		return navi::PathResult_InvalidPath;
	}

	navi::ConnectResult ConnectResult;

	navi::InitConnectResult(ConnectResult, StartPoli, EndPoli);

	navi::UtilConnect ConnectUtil(World, CalcInfo);

	if (ConnectUtil.SearchAStar(&ConnectResult, false, false))
	{
		return navi::PathResult_Valid;
	}
	else
	{
		return navi::PathResult_InvalidPath;
	}
}

navi::StraightLineResult navi::AccUtil::TestStraightLine(mm::Vec3& OutPos, const mm::Vec3& InPos0, const mm::Vec3& InPos1, float InUp, float InDown, uint32 InLodIndex)
{
	const navi::World* World = Manager->GetResourceManager().GetWorld(InLodIndex);
	navi::CalcInfo* CalcInfo = Manager->GetResourceManager().GetCalcInfo();

	navi::QueryResult QueryResult;

	navi::InitQueryResult(QueryResult, InPos0, InUp, InDown, 0.0f, 0.0f);

	navi::UtilQuery QueryUtil(World, CalcInfo);

	if (bIgnoreAvoidPolis)
	{
		QueryUtil.SetAllowFlags(false, navi::bin::PoliFlag_Avoid);
	}

	if (not QueryUtil.TestPointRay(&QueryResult))
	{
		return navi::StraightLineResult_Invalid;
	}

	mm::Vec3 PartialPos;

	navi::QueryRayResult QueryRayResult = QueryUtil.TestMeshVectorRay(PartialPos, QueryResult.Poli, QueryResult.ResultPos, InPos1);

	if (QueryRayResult == navi::QueryRayResult_Partial)
	{
		OutPos = PartialPos;

		return navi::StraightLineResult_Partial;
	}
	else if (QueryRayResult == navi::QueryRayResult_Valid)
	{
		OutPos = InPos1;

		return navi::StraightLineResult_Valid;
	}
	else
	{
		OutPos = InPos0;

		return navi::StraightLineResult_Invalid;
	}
}
