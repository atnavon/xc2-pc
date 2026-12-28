#include "GfEnvSensor.h"

#include "GfComProperty.h"
#include "GfFieldPartsColiUserData.h"

#include "fw/ColiCommon.h"
#include "fw/ColiQuery.h"

#include "idcoli/Obj.h"

#include "mm/CallStackManager.h"

void GfEnvSensor::SearchVertical(const mm::Vec3& InPosition, GfEnvSensorVertPacket& InOutPacket)
{
	InOutPacket.ResultFlags.Clear();

	if (InOutPacket.CheckFlags.TestAny(GfEnvSensorFlag_Ground, GfEnvSensorFlag_Water))
	{
		fw::ColiQueryResult QueryResult;
		fw::ColiQueryParams QueryParams;

		QueryParams.Type = fw::ColiQueryType_ResultMany;
		QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
		QueryParams.bReturnForce = true;
		QueryParams.MaterialFlags = fw::ColiMaterialFlag_None;

		if (InOutPacket.CheckFlags.Test(GfEnvSensorFlag_Ground))
		{
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Damage;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Kill;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Climb;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Slide;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Move;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Ladder;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Gimmick;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Solid;
		}

		if (InOutPacket.CheckFlags.Test(GfEnvSensorFlag_Water))
		{
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Water;
		}

		fw::ColiQuery::TestLine(QueryResult, InPosition + InOutPacket.DownDir * InOutPacket.StartDistance, InPosition + InOutPacket.DownDir * InOutPacket.EndDistance, QueryParams);

		if (QueryResult.HitCount > 0)
		{
			mm::Algo::Sort(QueryResult.Hits, QueryResult.Hits + QueryResult.HitCount, [&InOutPacket](const fw::ColiQueryHit& InHit1, const fw::ColiQueryHit& InHit2)
			{
				return mm::Vec3::Dot(InOutPacket.DownDir, InHit1.Position) < mm::Vec3::Dot(InOutPacket.DownDir, InHit2.Position);
			});

			if (InOutPacket.CheckFlags.Test(GfEnvSensorFlag_Water))
			{
				GfEnvMaterialId MaterialId = GfEnvMaterialId_None;
				GfEnvEffectId EffectId = GfEnvEffectId_None;
				uint32 DamageId = NO_INDEX;
				const fw::ColiQueryHit* WaterHit = nullptr;

				for (uint32 i = 0; i < QueryResult.HitCount; ++i)
				{
					const fw::ColiQueryHit& Hit = QueryResult.Hits[i];

					if (Hit.Material->PropertyBitmap & fw::ColiMaterialFlag_Water)
					{
						WaterHit = &Hit;
						MaterialId = GfEnvMaterialId(Hit.Material->Id);
						EffectId = GfEnvEffectId(Hit.Material->EffectId);

						if (Hit.Material->PropertyBitmap & fw::ColiMaterialFlag_Damage)
						{
							DamageId = Hit.Material->DamageId;
						}

						if ((Hit.Position.Y - 0.2f) <= InPosition.Y)
						{
							break;
						}
					}
					else if (Hit.Material->PropertyBitmap & fw::ColiMaterialFlag_Solid)
					{
						if ((Hit.Position.Y - 0.2f) <= InPosition.Y)
						{
							break;
						}

						WaterHit = nullptr;
						EffectId = GfEnvEffectId_None;
						DamageId = NO_INDEX;
					}
				}

				if (WaterHit)
				{
					InOutPacket.Data->Water.Height = WaterHit->Position.Y;
					InOutPacket.Data->Water.Plane = mm::Plane(WaterHit->Position, WaterHit->Normal);
					InOutPacket.Data->Water.DamageId = DamageId;
					InOutPacket.Data->Water.MaterialId = MaterialId;
					InOutPacket.Data->Water.EffectId = EffectId;

					InOutPacket.ResultFlags.Set(GfEnvSensorFlag_Water);
				}
			}

			if (InOutPacket.CheckFlags.Test(GfEnvSensorFlag_Ground))
			{
				const fw::ColiQueryHit* GroundHit = nullptr;

				for (uint32 i = 0; i < QueryResult.HitCount; ++i)
				{
					const fw::ColiQueryHit& Hit = QueryResult.Hits[i];

					if ((Hit.Position.Y - 0.2f) <= InPosition.Y
						and mm::Vec3::Dot(Hit.Normal, InOutPacket.DownDir) <= 0.0f
						and (Hit.Material->PropertyBitmap & fw::ColiMaterialFlag_Solid))
					{
						GroundHit = &Hit;

						break;
					}
				}

				if (GroundHit)
				{
					InOutPacket.Data->Ground.Position = GroundHit->Position;
					InOutPacket.Data->Ground.Plane = mm::Plane(GroundHit->Position, GroundHit->Normal);
					InOutPacket.Data->Ground.Color = mm::Col4::FromRGBA(GroundHit->Material->Color);
					InOutPacket.Data->Ground.Force = GroundHit->Force;
					InOutPacket.Data->Ground.MapObjHandle = GfObjHandle();

					if (GfFieldPartsColiUserData* ColiUserData = mm::RTTI::Cast<GfFieldPartsColiUserData>(GroundHit->UserData))
					{
						InOutPacket.Data->Ground.MapObjHandle = ColiUserData->GetObjHandle();
					}

					InOutPacket.Data->Ground.MaterialFlags = fw::ColiMaterialFlags(GroundHit->Material->PropertyBitmap);
					InOutPacket.Data->Ground.MaterialId = GfEnvMaterialId(GroundHit->Material->Id);
					InOutPacket.Data->Ground.EffectId = GfEnvEffectId(GroundHit->Material->EffectId);

					InOutPacket.ResultFlags.Set(GfEnvSensorFlag_Ground);
				}

				const fw::ColiQueryHit* KillHit = nullptr;

				for (uint32 i = 0; i < QueryResult.HitCount; ++i)
				{
					const fw::ColiQueryHit& Hit = QueryResult.Hits[i];

					if (mm::Vec3::Dot(Hit.Normal, InOutPacket.DownDir) <= 0.0f and (Hit.Material->PropertyBitmap & fw::ColiMaterialFlag_Kill))
					{
						KillHit = &Hit;

						break;
					}
				}

				if (KillHit)
				{
					InOutPacket.Data->Kill.Position = KillHit->Position;
					InOutPacket.Data->Kill.Plane = mm::Plane(KillHit->Position, KillHit->Normal);

					InOutPacket.ResultFlags.Set(GfEnvSensorFlag_Kill);
				}
			}
		}
	}

	if (InOutPacket.CheckFlags.Test(GfEnvSensorFlag_Damage))
	{
		fw::ColiQueryResult QueryResult;
		fw::ColiQueryParams QueryParams;

		QueryParams.Type = fw::ColiQueryType_ResultOne;
		QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
		QueryParams.MaterialFlags = fw::ColiMaterialFlag_Damage | fw::ColiMaterialFlag_Climb | fw::ColiMaterialFlag_Solid;

		fw::ColiQuery::TestLine(QueryResult, InPosition + InOutPacket.DownDir * InOutPacket.StartDistance, InPosition - InOutPacket.DownDir * InOutPacket.EndDistance, QueryParams);

		if (QueryResult.HitCount > 0)
		{
			const fw::ColiQueryHit* DamageHit = &QueryResult.Hits[0];

			InOutPacket.Data->Damage.Height = DamageHit->Position.Y;
			InOutPacket.Data->Damage.Plane = mm::Plane(DamageHit->Position, DamageHit->Normal);
			InOutPacket.Data->Damage.MaterialFlags = fw::ColiMaterialFlags(DamageHit->Material->PropertyBitmap);

			InOutPacket.ResultFlags.Set(GfEnvSensorFlag_Damage);
		}
	}
}

void GfEnvSensor::SearchHorizontal(const mm::Vec3& InPosition, GfEnvSensorHorzPacket& InOutPacket)
{
	InOutPacket.ResultFlags.Clear();

	InOutPacket.Data->WallObjHandle = GfObjHandle();

	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_None;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Damage;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Obstacle;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Climb;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Move;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Ladder;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Solid;

	if (InOutPacket.CheckFlags.Test(GfEnvSensorFlag_Wall))
	{
		fw::ColiQueryResult QueryResult;

		mm::Vec3 SearchPos = InPosition + mm::Vec3(0.0f, InOutPacket.WallHeight, 0.0f);
		mm::Vec3 SearchLineStart = SearchPos + InOutPacket.ForwardDir * InOutPacket.StartDistance;
		mm::Vec3 SearchLineEnd = SearchPos + InOutPacket.ForwardDir * InOutPacket.EndDistance;

		fw::ColiQuery::TestLine(QueryResult, SearchLineStart, SearchLineEnd, QueryParams);

		if (QueryResult.HitCount > 0)
		{
			const fw::ColiQueryHit* WallHit = &QueryResult.Hits[0];

			InOutPacket.Data->Wall.Plane = mm::Plane(WallHit->Position, WallHit->Normal);
			InOutPacket.Data->Wall.MaterialFlags = fw::ColiMaterialFlags(WallHit->Material->PropertyBitmap);
			InOutPacket.Data->Wall.Distance = mm::Plane::Distance(InOutPacket.Data->Wall.Plane, InPosition);

			InOutPacket.ResultFlags.Set(GfEnvSensorFlag_Wall);

			if (GfFieldPartsColiUserData* ColiUserData = mm::RTTI::Cast<GfFieldPartsColiUserData>(WallHit->UserData))
			{
				InOutPacket.Data->WallObjHandle = ColiUserData->GetObjHandle();
			}
		}
	}

	if (InOutPacket.CheckFlags.Test(GfEnvSensorFlag_Obstacle))
	{
		fw::ColiQueryResult QueryResult;

		mm::Vec3 SearchPos = InPosition + mm::Vec3(0.0f, InOutPacket.ObstacleHeight, 0.0f);
		mm::Vec3 SearchLineStart = SearchPos + InOutPacket.ForwardDir * InOutPacket.StartDistance;
		mm::Vec3 SearchLineEnd = SearchPos + InOutPacket.ForwardDir * InOutPacket.EndDistance;

		fw::ColiQuery::TestLine(QueryResult, SearchLineStart, SearchLineEnd, QueryParams);

		if (QueryResult.HitCount > 0)
		{
			const fw::ColiQueryHit* ObstacleHit = &QueryResult.Hits[0];

			InOutPacket.Data->Obstacle.Plane = mm::Plane(ObstacleHit->Position, ObstacleHit->Normal);
			InOutPacket.Data->Obstacle.MaterialFlags = fw::ColiMaterialFlags(ObstacleHit->Material->PropertyBitmap);
			InOutPacket.Data->Obstacle.Distance = mm::Plane::Distance(InOutPacket.Data->Obstacle.Plane, InPosition);

			InOutPacket.ResultFlags.Set(GfEnvSensorFlag_Obstacle);
		}
	}

	if (InOutPacket.CheckFlags.Test(GfEnvSensorFlag_ObstacleJump) and InOutPacket.ResultFlags.Test(GfEnvSensorFlag_Obstacle))
	{
		fw::ColiQueryResult QueryResult;

		mm::Vec3 SearchPos = InPosition + mm::Vec3(0.0f, InOutPacket.ObstacleJumpHeight, 0.0f);
		mm::Vec3 SearchLineStart = SearchPos + InOutPacket.ForwardDir * InOutPacket.StartDistance;
		mm::Vec3 SearchLineEnd = SearchPos + InOutPacket.ForwardDir * InOutPacket.EndDistance;

		fw::ColiQuery::TestLine(QueryResult, SearchLineStart, SearchLineEnd, QueryParams);

		if (QueryResult.HitCount > 0)
		{
			const fw::ColiQueryHit* ObstacleHit = &QueryResult.Hits[0];

			InOutPacket.Data->ObstacleJump.Plane = mm::Plane(ObstacleHit->Position, ObstacleHit->Normal);
			InOutPacket.Data->ObstacleJump.MaterialFlags = fw::ColiMaterialFlags(ObstacleHit->Material->PropertyBitmap);
			InOutPacket.Data->ObstacleJump.Distance = mm::Plane::Distance(InOutPacket.Data->ObstacleJump.Plane, InPosition);

			InOutPacket.ResultFlags.Set(GfEnvSensorFlag_ObstacleJump);
		}
	}
}

void GfEnvSensor::SearchGroundWallEnd(const mm::Vec3& InPosition, GfEnvSensorGroundWallEndPacket& InOutPacket)
{
	InOutPacket.ResultFlags.Clear();

	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_None;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Damage;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Climb;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Move;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Ladder;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Solid;

	if (InOutPacket.CheckFlags.Test(GfEnvSensorFlag_GroundWallEnd))
	{
		fw::ColiQueryResult QueryResult;

		mm::Vec3 SearchPosHorz = InPosition + InOutPacket.Offset;
		mm::Vec3 SearchLineStartHorz = SearchPosHorz + InOutPacket.ForwardDir * InOutPacket.StartDistanceHorz;
		mm::Vec3 SearchLineEndHorz = SearchPosHorz + InOutPacket.ForwardDir * InOutPacket.EndDistanceHorz;

		fw::ColiQuery::TestLine(QueryResult, SearchLineStartHorz, SearchLineEndHorz, QueryParams);

		if (QueryResult.HitCount == 0)
		{
			mm::Vec3 SearchPosVert = SearchLineEndHorz;
			mm::Vec3 SearchLineStartVert = SearchPosVert + InOutPacket.DownDir * InOutPacket.StartDistanceVert;
			mm::Vec3 SearchLineEndVert = SearchPosVert + InOutPacket.DownDir * InOutPacket.EndDistanceVert;

			fw::ColiQuery::TestLine(QueryResult, SearchLineStartVert, SearchLineEndVert, QueryParams);

			if (QueryResult.HitCount > 0 and QueryResult.Hits[0].Position.Y >= InPosition.Y)
			{
				const fw::ColiQueryHit* GroundWallEndHit = &QueryResult.Hits[0];

				InOutPacket.Data->Position = GroundWallEndHit->Position;
				InOutPacket.Data->Plane = mm::Plane(GroundWallEndHit->Position, GroundWallEndHit->Normal);
				InOutPacket.Data->MaterialFlags = fw::ColiMaterialFlags(GroundWallEndHit->Material->PropertyBitmap);

				InOutPacket.ResultFlags.Set(GfEnvSensorFlag_GroundWallEnd);
			}
		}
	}
}

void GfEnvSensor::SearchWallDescend(const mm::Vec3& InPosition, GfEnvSensorWallDescendPacket& InOutPacket)
{
	InOutPacket.ResultFlags.Clear();

	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_None;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Damage;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Obstacle;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Climb;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Ladder;
	QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Solid;

	if (InOutPacket.CheckFlags.Test(GfEnvSensorFlag_WallDescend))
	{
		fw::ColiQueryResult QueryResult;

		mm::Vec3 SearchPosVert = InPosition + InOutPacket.Offset;
		mm::Vec3 SearchLineStartVert = SearchPosVert + InOutPacket.DownDir * InOutPacket.StartDistanceVert;
		mm::Vec3 SearchLineEndVert = SearchPosVert + InOutPacket.DownDir * InOutPacket.EndDistanceVert;

		fw::ColiQuery::TestLine(QueryResult, SearchLineStartVert, SearchLineEndVert, QueryParams);

		if (QueryResult.HitCount == 0)
		{
			mm::Vec3 SearchPosHorz = SearchLineEndVert;
			mm::Vec3 SearchLineStartHorz = SearchPosHorz - InOutPacket.ForwardDir * InOutPacket.StartDistanceHorz;
			mm::Vec3 SearchLineEndHorz = SearchPosHorz - InOutPacket.ForwardDir * InOutPacket.EndDistanceHorz;

			fw::ColiQuery::TestLine(QueryResult, SearchLineStartHorz, SearchLineEndHorz, QueryParams);

			if (QueryResult.HitCount > 0 and (QueryResult.Hits[0].Material->PropertyBitmap & (fw::ColiMaterialFlag_Climb | fw::ColiMaterialFlag_Ladder)))
			{
				const fw::ColiQueryHit* WallDescendHit = &QueryResult.Hits[0];

				InOutPacket.Data->Plane = mm::Plane(WallDescendHit->Position, WallDescendHit->Normal);
				InOutPacket.Data->MaterialFlags = fw::ColiMaterialFlags(WallDescendHit->Material->PropertyBitmap);
				InOutPacket.Data->Distance = mm::Plane::Distance(InOutPacket.Data->Plane, InPosition);

				InOutPacket.ResultFlags.Set(GfEnvSensorFlag_WallDescend);
			}
		}
	}
}

GfEnvSensor::GfEnvSensor()
{
}

GfEnvSensor::~GfEnvSensor()
{
}

void GfEnvSensor::Check(const fw::Transform& InTransform, const GfEnvSensorParams& InParams)
{
	Transform = InTransform;
	ResultFlags.Clear();

	mm::Vec3 Pos = InTransform.Position;
	mm::Vec3 DownDir = -mm::Vec3::UnitY;
	mm::Vec3 ForwardDir = mm::Vec3::Normalize(mm::Vec3::Cross(mm::Quat::Rotate(InTransform.Rotation, mm::Vec3::UnitX), mm::Vec3::UnitY));

	GfEnvSensorVertPacket VerticalPacket;

	VerticalPacket.CheckFlags = CheckFlags;
	VerticalPacket.DownDir = DownDir;
	VerticalPacket.StartDistance = -InParams.SearchVertUp;
	VerticalPacket.EndDistance = InParams.SearchVertDown;
	VerticalPacket.Data = &VerticalInfo;

	SearchVertical(Pos, VerticalPacket);

	ResultFlags.Set(VerticalPacket.ResultFlags);

	GfEnvSensorHorzPacket HorizontalPacket;

	HorizontalPacket.CheckFlags = CheckFlags;
	HorizontalPacket.ForwardDir = ForwardDir;
	HorizontalPacket.StartDistance = 0.0f;
	HorizontalPacket.EndDistance = InParams.ObstacleSearchLength;
	HorizontalPacket.ObstacleHeight = InParams.ObstacleHeightBase;
	HorizontalPacket.ObstacleJumpHeight = InParams.ObstacleHeightJump;
	HorizontalPacket.WallHeight = WallHeight;
	HorizontalPacket.Data = &HorizontalInfo;

	SearchHorizontal(Pos, HorizontalPacket);

	ResultFlags.Set(HorizontalPacket.ResultFlags);

	if (not ResultFlags.Test(GfEnvSensorFlag_Damage) or (VerticalInfo.Damage.Height - Pos.Y) > InParams.WallEndHeight)
	{
		GfEnvSensorGroundWallEndPacket GroundWallEndPacket;

		GroundWallEndPacket.CheckFlags = CheckFlags;
		GroundWallEndPacket.Offset = mm::Vec3(0.0f, InParams.WallEndHeight, 0.0f);
		GroundWallEndPacket.ForwardDir = ForwardDir;
		GroundWallEndPacket.DownDir = DownDir;
		GroundWallEndPacket.StartDistanceHorz = 0.0f;
		GroundWallEndPacket.EndDistanceHorz = InParams.WallEndMoveDist;
		GroundWallEndPacket.StartDistanceVert = 0.0f;
		GroundWallEndPacket.EndDistanceVert = InParams.WallEndSearchDown;
		GroundWallEndPacket.Data = &GroundWallEnd;

		SearchGroundWallEnd(InTransform.Position, GroundWallEndPacket);

		ResultFlags.Set(GroundWallEndPacket.ResultFlags);
	}

	if (not ResultFlags.Test(GfEnvSensorFlag_Obstacle) or mm::Plane::Distance(HorizontalInfo.Obstacle.Plane, Pos) > InParams.DescendWallSearchFront)
	{
		GfEnvSensorWallDescendPacket WallDescendPacket;

		WallDescendPacket.CheckFlags = CheckFlags;
		WallDescendPacket.Offset = mm::Quat::Rotate(InTransform.Rotation, mm::Vec3(0.0f, InParams.ObstacleHeightBase, InParams.DescendWallSearchFront));
		WallDescendPacket.ForwardDir = ForwardDir;
		WallDescendPacket.DownDir = DownDir;
		WallDescendPacket.StartDistanceHorz = 0.0f;
		WallDescendPacket.EndDistanceHorz = InParams.DescendWallSearchDist;
		WallDescendPacket.StartDistanceVert = 0.0f;
		WallDescendPacket.EndDistanceVert = InParams.DescendWallSearchDown;
		WallDescendPacket.Data = &WallDescend;

		SearchWallDescend(InTransform.Position, WallDescendPacket);

		ResultFlags.Set(WallDescendPacket.ResultFlags);
	}
}

void GfEnvSensor::WriteBackProperty(bool bInLanding, GfEnvProperty* InEnvProperty)
{
	if (not InEnvProperty)
	{
		return;
	}

	InEnvProperty->bLanding = bInLanding;

	if (ResultFlags.Test(GfEnvSensorFlag_Ground))
	{
		InEnvProperty->Ground[GfEnvGroundType_Root].Position = VerticalInfo.Ground.Position;
		InEnvProperty->Ground[GfEnvGroundType_Root].Plane = VerticalInfo.Ground.Plane;
		InEnvProperty->Ground[GfEnvGroundType_Root].MaterialFlags = VerticalInfo.Ground.MaterialFlags;
		InEnvProperty->Ground[GfEnvGroundType_Root].MaterialId = VerticalInfo.Ground.MaterialId;
		InEnvProperty->Ground[GfEnvGroundType_Root].Color = VerticalInfo.Ground.Color;
		InEnvProperty->Ground[GfEnvGroundType_Root].EffectId = VerticalInfo.Ground.EffectId;

		InEnvProperty->Flags.Set(GfEnvPropertyFlag_Ground);
	}
	else
	{
		InEnvProperty->Flags.Clear(GfEnvPropertyFlag_Ground);
	}

	if (ResultFlags.Test(GfEnvSensorFlag_Water))
	{
		InEnvProperty->Water.Height = VerticalInfo.Water.Height;
		InEnvProperty->Water.PlayerDepth = VerticalInfo.Water.Height - Transform.Position.Y;

		if (ResultFlags.Test(GfEnvSensorFlag_Ground))
		{
			InEnvProperty->Water.Depth = VerticalInfo.Water.Height - VerticalInfo.Ground.Position.Y;
		}
		else
		{
			InEnvProperty->Water.Depth = FLT_MAX;
		}

		InEnvProperty->Water.Plane = VerticalInfo.Water.Plane;
		InEnvProperty->Water.MaterialId = VerticalInfo.Water.MaterialId;
		InEnvProperty->Water.EffectId = VerticalInfo.Water.EffectId;
		InEnvProperty->Water.DamageId = VerticalInfo.Water.DamageId;

		InEnvProperty->Flags.Set(GfEnvPropertyFlag_Water);
	}
	else
	{
		InEnvProperty->Flags.Clear(GfEnvPropertyFlag_Water);
	}
}

void GfEnvSensor::SetCheckFlag(GfEnvSensorFlag InFlag, bool bInEnable)
{
	CheckFlags.Set(InFlag, bInEnable);
}

void GfEnvSensor::SetWallHeight(float InHeight)
{
	WallHeight = InHeight;
}

const GfEnvGroundInfo* GfEnvSensor::GetGroundInfo() const
{
	if (ResultFlags.Test(GfEnvSensorFlag_Ground))
	{
		return &VerticalInfo.Ground;
	}
	else
	{
		return nullptr;
	}
}

const GfEnvWaterInfo* GfEnvSensor::GetWaterInfo() const
{
	if (ResultFlags.Test(GfEnvSensorFlag_Water))
	{
		return &VerticalInfo.Water;
	}
	else
	{
		return nullptr;
	}
}

const GfEnvKillInfo* GfEnvSensor::GetKillInfo() const
{
	if (ResultFlags.Test(GfEnvSensorFlag_Kill))
	{
		return &VerticalInfo.Kill;
	}
	else
	{
		return nullptr;
	}
}

const GfEnvDamageInfo* GfEnvSensor::GetDamageInfo() const
{
	if (ResultFlags.Test(GfEnvSensorFlag_Damage))
	{
		return &VerticalInfo.Damage;
	}
	else
	{
		return nullptr;
	}
}

const GfEnvObstacleInfo* GfEnvSensor::GetObstacleInfo() const
{
	if (ResultFlags.Test(GfEnvSensorFlag_Obstacle))
	{
		return &HorizontalInfo.Obstacle;
	}
	else
	{
		return nullptr;
	}
}

const GfEnvObstacleInfo* GfEnvSensor::GetWallInfo() const
{
	if (ResultFlags.Test(GfEnvSensorFlag_Wall))
	{
		return &HorizontalInfo.Wall;
	}
	else
	{
		return nullptr;
	}
}

const GfEnvGroundInfo* GfEnvSensor::GetWallEndGroundInfo() const
{
	if (ResultFlags.Test(GfEnvSensorFlag_GroundWallEnd))
	{
		return &GroundWallEnd;
	}
	else
	{
		return nullptr;
	}
}

const GfEnvObstacleInfo* GfEnvSensor::GetDescendWallInfo() const
{
	if (ResultFlags.Test(GfEnvSensorFlag_WallDescend))
	{
		return &WallDescend;
	}
	else
	{
		return nullptr;
	}
}

GfObjHandle GfEnvSensor::GetWallObjHandle() const
{
	return HorizontalInfo.WallObjHandle;
}

bool GfEnvSensor::IsGround() const
{
	return ResultFlags.Test(GfEnvSensorFlag_Ground);
}

bool GfEnvSensor::IsWater() const
{
	return ResultFlags.Test(GfEnvSensorFlag_Water);
}

bool GfEnvSensor::IsDamage() const
{
	return ResultFlags.Test(GfEnvSensorFlag_Damage);
}

bool GfEnvSensor::IsKill() const
{
	return ResultFlags.Test(GfEnvSensorFlag_Kill);
}

bool GfEnvSensor::IsObstacle() const
{
	return ResultFlags.Test(GfEnvSensorFlag_Obstacle);
}

bool GfEnvSensor::IsObstacleJump() const
{
	return ResultFlags.Test(GfEnvSensorFlag_ObstacleJump);
}

bool GfEnvSensor::IsWallDescend() const
{
	return ResultFlags.Test(GfEnvSensorFlag_WallDescend);
}

float GfEnvSensor::GetWallHeight() const
{
	return WallHeight;
}
