#pragma once

#include "ssd.h"

#include "Object.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ssd)

class Listener : public ssd::Object
{
public:
	Listener();
	virtual ~Listener() override;
	void Initialize();
	void Finalize();
	void UpdateGameFrame(float InDeltaTime);
	void SetConnected(bool bInConnected);
	void SetPosition(const mm::Vec3& InPosition);
	void SetOrientation(const mm::Vec3& InForward, const mm::Vec3& InUp);
	void SetVelocity(const mm::Vec3& InVelocity);
	bool IsConnected() const;
	const mm::Vec3& GetPosition() const;
	const mm::Vec3& GetForward() const;
	const mm::Vec3& GetUp() const;
	const mm::Vec3& GetVelocity() const;
	const mm::Mat44& GetViewMatrix() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ssd::Listener);
	bool bInitialized = false;
	bool bConnected = false;
	bool bPositionChange = false;
	bool bVelocityChange = false;
	bool bMatrixChange = false;
	bool bMove = false;
	mm::Mat44 ViewMatrix = mm::Mat44::Identity;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Forward = mm::Vec3::Zero;
	mm::Vec3 Up = mm::Vec3::Zero;
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 PendingPosition = mm::Vec3::Zero;
	mm::Vec3 PendingForward = mm::Vec3::Zero;
	mm::Vec3 PendingUp = mm::Vec3::Zero;
	mm::Vec3 PendingVelocity = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
