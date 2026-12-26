#include "Actor3D.h"

ssd::Actor3D::Actor3D()
	: ssd::Actor(ssd::ObjectType_Actor3D)
{
}

ssd::Actor3D::~Actor3D()
{
}

bool ssd::Actor3D::Initialize()
{
	if (not Actor::Initialize())
	{
		return false;
	}

	bPositionChange = false;
	bVelocityChange = false;
	Listener = nullptr;

	return true;
}

void ssd::Actor3D::UpdateGameFrame(float InDeltaTime)
{
	if (bPositionChange)
	{
		if (not bVelocityChange)
		{
			Velocity = (PendingPosition - Position) / InDeltaTime;
		}

		Position = PendingPosition;
	}

	bPositionChange = false;
	bVelocityChange = false;
}

void ssd::Actor3D::SetListener(ssd::Listener* InListener)
{
	Listener = InListener;
}

void ssd::Actor3D::SetVolume(float InVolume)
{
	Volume = InVolume;
}

void ssd::Actor3D::SetPosition(const mm::Vec3& InPosition)
{
	PendingPosition = InPosition;
	bPositionChange = true;
}

void ssd::Actor3D::SetVelocity(const mm::Vec3& InVelocity)
{
	Velocity = InVelocity;
	bVelocityChange = true;
}

ssd::Listener* ssd::Actor3D::GetListener() const
{
	return Listener;
}

const mm::Vec3& ssd::Actor3D::GetPosition() const
{
	return Position;
}

const mm::Vec3& ssd::Actor3D::GetVelocity() const
{
	return Velocity;
}
