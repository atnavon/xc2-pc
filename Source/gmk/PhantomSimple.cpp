#include "PhantomSimple.h"

#include "Obj.h"
#include "Phantom.h"

gmk::PhantomSimple::PhantomSimple()
{
}

gmk::PhantomSimple::~PhantomSimple()
{
	Dispose();
}

void gmk::PhantomSimple::Create(const gmk::PhantomSimpleParams& InParams)
{
	Dispose();

	Params = InParams;

	fw::ColiPhantomParams ColiParams;

	switch (InParams.Type)
	{
		case gmk::PhantomType_Sphere:
			ColiParams.Shape.Type = fw::ColiShapeType_Sphere;
			ColiParams.Shape.Sphere.Radius = InParams.Size.X;
			break;
		case gmk::PhantomType_Capsule:
			ColiParams.Shape.Type = fw::ColiShapeType_Capsule;
			ColiParams.Shape.Capsule.Height = InParams.Size.Y;
			ColiParams.Shape.Capsule.Radius = InParams.Size.X;
			break;
		case gmk::PhantomType_Box:
			ColiParams.Shape.Type = fw::ColiShapeType_Box;
			ColiParams.Shape.Box.Size = InParams.Size;
			break;
	}

	ColiObj <<= fw::ColiObj::CreatePhantom(ColiParams, nullptr);
	ColiObj->SetMatrix(mm::Mat44::YawPitchRollTranslation(InParams.Rotation, InParams.Position));
}

void gmk::PhantomSimple::Create(gmk::Obj* InObj)
{
	gmk::PhantomSimpleParams PhantomParams;

	switch (InObj->GetShapeType())
	{
		case gmk::ShapeType_Sphere:
		{
			PhantomParams.Type = gmk::PhantomType_Sphere;
			PhantomParams.Size.X = mm::Math::Abs(InObj->GetScale().X * 0.5f);

			break;
		}
		case gmk::ShapeType_Capsule:
		{
			PhantomParams.Type = gmk::PhantomType_Capsule;
			PhantomParams.Size.X = mm::Math::Abs(InObj->GetScale().X * 0.5f);
			PhantomParams.Size.Y = mm::Math::Abs(InObj->GetScale().Y);

			break;
		}
		case gmk::ShapeType_Box:
		{
			PhantomParams.Type = gmk::PhantomType_Box;
			PhantomParams.Size = mm::Vec3::Abs(InObj->GetScale() * 0.5f);

			break;
		}
		default:
		{
			return;
		}
	}

	PhantomParams.Position = InObj->GetPosition();
	PhantomParams.Rotation = InObj->GetRotation();

	Create(PhantomParams);
}

void gmk::PhantomSimple::Dispose()
{
	if (ColiObj)
	{
		ColiObj->SetUserData(nullptr);

		mm::SafeRelease(ColiObj);
	}
}

void gmk::PhantomSimple::SetUserData(fw::ColiUserData* InUserData)
{
	ColiObj->SetUserData(InUserData);
}

bool gmk::PhantomSimple::IsValid() const
{
	return ColiObj != nullptr;
}
