#include "Obj.h"

#include "Binary.h"
#include "IObjList.h"
#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/IGfObjListener.h"

gmk::Obj::Obj()
{
}

gmk::Obj::~Obj()
{
	gmk::Obj::DisposeBase();
}

void gmk::Obj::Create(const gmk::ObjParams& InParams)
{
	Dispose();

	Params = InParams;
}

void gmk::Obj::Dispose()
{
	Params = gmk::ObjParams();
}

void gmk::Obj::Update(float InDeltaTime)
{
}

void gmk::Obj::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	if (InType == GfObjEventType_DestroyBegin)
	{
		gmk::Util::UnbindGameObj(InGameObjHandle);
	}
}

void gmk::Obj::OnPlayerAccessed(GfObjHandle InGameObjHandle)
{
}

void gmk::Obj::SetDisp(bool bInDisp)
{
}

void gmk::Obj::ApplyDisp()
{
}

bool gmk::Obj::IsValid() const
{
	if (not BaseParams.List)
	{
		return false;
	}

	if (not Params.BinData)
	{
		return false;
	}

	return true;
}

bool gmk::Obj::IsValidView() const
{
	return true;
}

uint32 gmk::Obj::GetGameObjCount() const
{
	return 0;
}

GfObjHandle gmk::Obj::GetGameObjHandle(uint32 InIndex) const
{
	return GfObjHandle();
}

void gmk::Obj::CreateBase(const gmk::ObjBaseParams& InBaseParams)
{
	DisposeBase();

	BaseParams = InBaseParams;
}

void gmk::Obj::DisposeBase()
{
	BaseParams = gmk::ObjBaseParams();
}

mm::Vec3 gmk::Obj::GetPositionInShape(bool bInVertical) const
{
	switch (GetShapeType())
	{
		case gmk::ShapeType_Sphere:
		{
			mm::Vec3 RandAngle;

			RandAngle.X = bInVertical ? mm::ThreadRand::Float(MM_PI2) : 0.0f;
			RandAngle.Y = mm::ThreadRand::Float(MM_PI2);
			RandAngle.Z = 0.0f;

			float RandRadius = mm::ThreadRand::Float(0.5f);
			mm::Vec3 RandOffset = mm::Quat::Rotate(mm::Quat::YawPitchRoll(RandAngle), mm::Vec3::UnitZ * RandRadius);

			return mm::Mat44::TransformPos(GetMatrix(false), RandOffset);
		}
		case gmk::ShapeType_Box:
		{
			mm::Vec3 RandOffset;

			RandOffset.X = mm::ThreadRand::Float(-0.5f, 0.5f);
			RandOffset.Y = bInVertical ? mm::ThreadRand::Float(-0.5f, 0.5f) : 0.0f;
			RandOffset.Z = mm::ThreadRand::Float(-0.5f, 0.5f);

			return mm::Mat44::TransformPos(GetMatrix(false), RandOffset);
		}
		case gmk::ShapeType_Capsule:
		{
			mm::Vec3 RandAngle;

			RandAngle.X = bInVertical ? mm::ThreadRand::Float(MM_PI2) : 0.0f;
			RandAngle.Y = mm::ThreadRand::Float(MM_PI2);
			RandAngle.Z = 0.0f;

			float RandRadius = mm::ThreadRand::Float(0.5f);
			mm::Vec3 RandOffset = mm::Quat::Rotate(mm::Quat::YawPitchRoll(RandAngle), mm::Vec3::UnitZ * RandRadius);

			RandOffset.Y = bInVertical ? mm::ThreadRand::Float(-0.5f, 0.5f) : 0.0f;

			return mm::Mat44::TransformPos(GetMatrix(false), RandOffset);
		}
		default:
		{
			return GetPosition();
		}
	}
}

float gmk::Obj::GetSnapToGroundRange() const
{
	switch (GetShapeType())
	{
		case gmk::ShapeType_Point:
		case gmk::ShapeType_Box:
			return GetScale().Y;
		case gmk::ShapeType_Sphere:
			return GetScale().X;
		case gmk::ShapeType_Capsule:
			return GetScale().X + GetScale().Y;
		default:
			return 1.0f;
	}
}

bool gmk::Obj::GetPositionSnapToGround(mm::Vec3& OutSnapPosition, const mm::Vec3& InPosition, bool bInIgnoreHeight) const
{
	float Range = GetSnapToGroundRange();
	mm::Vec3 TestPosition = InPosition;

	if (bInIgnoreHeight)
	{
		TestPosition.Y = GetPosition().Y;
	}

	TestPosition.Y += Range * 0.5f;

	return gmk::Util::GetPositionYSnap(OutSnapPosition, TestPosition, Range);
}

bool gmk::Obj::IsInsideShape(const mm::Vec3& InPosition, float InRadius) const
{
	switch (GetShapeType())
	{
		case gmk::ShapeType_None:
		case gmk::ShapeType_Point:
		{
			if (mm::Vec3::DistanceSqr(InPosition, GetPosition()) >= mm::Math::Sqr(InRadius))
			{
				return false;
			}

			return true;
		}
		case gmk::ShapeType_Sphere:
		{
			float Radius = GetScale().X * 0.5f;

			if (mm::Vec3::DistanceSqr(InPosition, GetPosition()) >= mm::Math::Sqr(Radius + InRadius))
			{
				return false;
			}

			return true;
		}
		case gmk::ShapeType_Box:
		{
			mm::Vec3 HalfExtents = GetScale() * 0.5f;
			mm::Vec3 LocalPosition = mm::Vec3::Abs(mm::Mat44::TransformPos(mm::Mat44::Invert(GetMatrix(true)), InPosition));

			if (LocalPosition.X >= HalfExtents.X + InRadius)
			{
				return false;
			}

			if (LocalPosition.Y >= HalfExtents.Y + InRadius)
			{
				return false;
			}

			if (LocalPosition.Z >= HalfExtents.Z + InRadius)
			{
				return false;
			}

			return true;
		}
		case gmk::ShapeType_Capsule:
		{
			float Radius = GetScale().X * 0.5f;
			float HalfHeight = GetScale().Y * 0.5f;
			mm::Vec3 LocalPosition = mm::Vec3::Abs(mm::Mat44::TransformPos(mm::Mat44::Invert(GetMatrix(true)), InPosition));
			float LineDistanceSqr = mm::Vec2::LengthSqr(mm::Vec2(LocalPosition));

			if (LineDistanceSqr >= mm::Math::Sqr(Radius + InRadius))
			{
				return false;
			}

			if (LocalPosition.Y < HalfHeight + InRadius)
			{
				return true;
			}

			if (mm::Vec3::DistanceSqr(LocalPosition, mm::Vec3(0.0f, HalfHeight, 0.0f)) < mm::Math::Sqr(Radius + InRadius))
			{
				return true;
			}

			return false;
		}
	}

	return false;
}

const char* gmk::Obj::GetName() const
{
	return BaseParams.BinInfo->Name;
}

gmk::ShapeType gmk::Obj::GetShapeType() const
{
	return BaseParams.BinInfo->ShapeType;
}

const bdat::Sheet* gmk::Obj::GetSheet() const
{
	return BaseParams.List->GetSheet();
}

uint32 gmk::Obj::GetId() const
{
	return Params.Id;
}

gmk::IObjList* gmk::Obj::GetList() const
{
	return BaseParams.List;
}

gmk::Set* gmk::Obj::GetSet() const
{
	return BaseParams.List->GetParams().Set;
}

mm::Vec3 gmk::Obj::GetPosition() const
{
	return BaseParams.BinTransform->Position;
}

mm::Vec3 gmk::Obj::GetRotation() const
{
	return BaseParams.BinTransform->Rotation;
}

mm::Vec3 gmk::Obj::GetScale() const
{
	return BaseParams.BinTransform->Scale;
}

mm::Mat44 gmk::Obj::GetMatrix(bool bInNoScale) const
{
	mm::Mat44 Matrix;

	switch (GetShapeType())
	{
		case gmk::ShapeType_None:
		case gmk::ShapeType_Point:
		{
			Matrix = mm::Mat44::YawPitchRollTranslation(GetRotation(), GetPosition());

			break;
		}
		case gmk::ShapeType_Sphere:
		{
			Matrix = mm::Mat44::YawPitchRollTranslation(GetRotation(), GetPosition());

			if (not bInNoScale)
			{
				mm::Mat44::ScaleInline(Matrix, GetScale().X);
			}

			break;
		}
		case gmk::ShapeType_Box:
		{
			Matrix = mm::Mat44::YawPitchRollTranslation(GetRotation(), GetPosition());

			if (not bInNoScale)
			{
				mm::Mat44::ScaleInline(Matrix, GetScale());
			}

			break;
		}
		case gmk::ShapeType_Capsule:
		{
			Matrix = mm::Mat44::YawPitchRollTranslation(GetRotation(), GetPosition());

			if (not bInNoScale)
			{
				mm::Mat44::ScaleInline(Matrix, mm::Vec3(GetScale().X, GetScale().Y, GetScale().X));
			}

			break;
		}
		default:
		{
			Matrix = mm::Mat44::Translation(GetPosition());

			break;
		}
	}

	return Matrix;
}

bool gmk::Obj::CanCreateGameObj() const
{
	if (gmk::Set* Set = GetSet())
	{
		if (not Set->CanCreateGameObj())
		{
			return false;
		}
	}

	return true;
}

bool gmk::Obj::IsAreaShape() const
{
	switch (GetShapeType())
	{
		case gmk::ShapeType_Sphere:
		case gmk::ShapeType_Box:
		case gmk::ShapeType_Capsule:
			return true;
	}

	return false;
}
