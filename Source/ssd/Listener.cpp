#include "Listener.h"

#include "System.h"

ssd::Listener::Listener()
	: ssd::Object(ssd::ObjectType_Listener)
{
	Initialize();
}

ssd::Listener::~Listener()
{
	Finalize();
}

void ssd::Listener::Initialize()
{
	if (not bInitialized)
	{
		ssd::System::Get().AddListener(this);

		bInitialized = true;
	}
}

void ssd::Listener::Finalize()
{
	if (bInitialized)
	{
		bInitialized = false;

		ssd::System::Get().RemoveListener(this);
	}
}

void ssd::Listener::UpdateGameFrame(float InDeltaTime)
{
	if (bMove)
	{
		PendingVelocity = (PendingPosition - Position) / InDeltaTime;
		bVelocityChange = true;
	}

	if (bPositionChange or bVelocityChange)
	{
		Position = PendingPosition;
		Forward = PendingForward;
		Up = PendingUp;
		Velocity = PendingVelocity;

		bMove = false;
		bPositionChange = false;
		bVelocityChange = false;

		ViewMatrix = mm::Mat44::LookTo(Position, Forward, Up);
		bMatrixChange = true;
	}
}

void ssd::Listener::SetConnected(bool bInConnected)
{
	bConnected = bInConnected;

	if (bInConnected)
	{
		bPositionChange = true;
	}
}

void ssd::Listener::SetPosition(const mm::Vec3& InPosition)
{
	PendingPosition = InPosition;
	bPositionChange = true;
	bMove = true;
}

void ssd::Listener::SetOrientation(const mm::Vec3& InForward, const mm::Vec3& InUp)
{
	PendingForward = InForward;
	PendingUp = InUp;
	bPositionChange = true;
	bMove = true;
}

void ssd::Listener::SetVelocity(const mm::Vec3& InVelocity)
{
	PendingVelocity = InVelocity;
	bVelocityChange = true;
	bMove = false;
}

bool ssd::Listener::IsConnected() const
{
	return bConnected;
}

const mm::Vec3& ssd::Listener::GetPosition() const
{
	return Position;
}

const mm::Vec3& ssd::Listener::GetForward() const
{
	return Forward;
}

const mm::Vec3& ssd::Listener::GetUp() const
{
	return Up;
}

const mm::Vec3& ssd::Listener::GetVelocity() const
{
	return Velocity;
}

const mm::Mat44& ssd::Listener::GetViewMatrix() const
{
	return ViewMatrix;
}
